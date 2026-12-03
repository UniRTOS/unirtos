// Copyright 2024-2025 Beken
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "qosa_def.h"
#include "qosa_sys.h"
#include "qosa_log.h"
#include <driver/int.h>

#include "avdk_crc.h"
#include "video_frame_que.h"
#include "frame_buffer.h"

#define QOS_LOG_TAG QOSA_MAKE_LOG_TAG('V', 'E', 'G', 'I')

#define FB_LIST_MAX_COUNT (3)
#define MJPEG_MAX_FRAME_COUNT     (4)
#define H264_MAX_FRAME_COUNT      (6)
#define YUV_MAX_FRAME_COUNT       (3)

typedef struct
{
    uint8_t count;
    image_format_t format;
    qosa_msgq_t free_que;
    qosa_msgq_t ready_que;
} frame_queue_t;

typedef struct
{
    uint32_t frame;
} frame_msg_t;

frame_queue_t frame_queue[FB_LIST_MAX_COUNT];

static int get_frame_buffer_list_index(image_format_t format)
{
    int index = -1;
    switch (format)
    {
        case IMAGE_MJPEG:
            index = 0;
            break;
        case IMAGE_H264:
            index = 1;
            break;
        case IMAGE_YUV:
            index = 2;
            break;
        default:
            break;
    }

    return index;
}

/**
 * @brief 初始化frame_queue数据结构
 * 
 * @param format 图像格式
 * @return bk_err_t 初始化结果
 */
int frame_queue_init(image_format_t format)
{
    int ret = QOSA_ERROR_GENERAL;
    int index = -1;
    uint8_t frame_count = 0;
    
    // 获取对应格式的索引和帧数量
    switch (format)
    {
        case IMAGE_MJPEG:
            index = 0;
            frame_count = MJPEG_MAX_FRAME_COUNT;
            break;
        case IMAGE_H264:
            index = 1;
            frame_count = H264_MAX_FRAME_COUNT;
            break;
        case IMAGE_YUV:
            index = 2;
            frame_count = YUV_MAX_FRAME_COUNT;
            break;
        default:
            break;
    }

    if (index < 0 || index >= FB_LIST_MAX_COUNT)
    {
        QLOGE("%s, %d index:%d\n", __func__, __LINE__, index);
        return ret;
    }

    // 检查是否已经初始化
    if (frame_queue[index].count > 0)
    {
        ret = QOSA_OK;
        QLOGD("%s, %d alredy init:%d\n", __func__, __LINE__, format);
        return ret;
    }

    // 初始化frame_queue结构
    frame_queue[index].count = frame_count;
    frame_queue[index].format = format;

    // 初始化队列
    // 注意：这里需要根据实际的beken_queue_t定义来实现队列初始化
    // 假设beken_queue_t有相应的初始化函数
    ret = qosa_msgq_create(&frame_queue[index].free_que, sizeof(frame_msg_t), frame_count);
    if (ret != QOSA_OK)
    {
        QLOGD("%s, %d free_que init fail:%d\n", __func__, __LINE__, ret);
        return ret;
    }

    for (int i = 0; i < frame_count; i++)
    {
        frame_msg_t msg;
        msg.frame = 0;
        qosa_msgq_release(frame_queue[index].free_que, sizeof(frame_msg_t), (qosa_uint8_t* )&msg, QOSA_NO_WAIT);
    }

    ret = qosa_msgq_create(&frame_queue[index].ready_que, sizeof(frame_msg_t), frame_count);
    if (ret != QOSA_OK)
    {
        // 如果ready_que初始化失败，需要释放已经初始化的free_que
        qosa_msgq_delete(frame_queue[index].free_que);
        QLOGD("%s, %d ready_que init fail:%d\n", __func__, __LINE__, ret);
        return ret;
    }

    return ret;
}

/**
 * @brief 初始化所有frame_queue数据结构
 * 
 * @return bk_err_t 初始化结果
 */
int frame_queue_init_all(void)
{
    // 初始化所有格式的frame_queue
    if (frame_queue_init(IMAGE_MJPEG) != QOSA_OK)
    {
        return QOSA_ERROR_GENERAL;
    }

    if (frame_queue_init(IMAGE_H264) != QOSA_OK)
    {
        return QOSA_ERROR_GENERAL;
    }

    if (frame_queue_init(IMAGE_YUV) != QOSA_OK)
    {
        return QOSA_ERROR_GENERAL;
    }

    return QOSA_OK;
}

/**
 * @brief 释放frame_queue数据结构
 * 
 * @param format 图像格式
 * @return bk_err_t 释放结果
 */
int frame_queue_deinit(image_format_t format)
{
    int index = -1;
    
    // 获取对应格式的索引
    index = get_frame_buffer_list_index(format);
    if (index < 0 || index >= FB_LIST_MAX_COUNT)
    {
        QLOGE("%s, %d index:%d\n", __func__, __LINE__, index);
        return QOSA_ERROR_GENERAL;
    }

    // 检查是否已经初始化
    if (frame_queue[index].count == 0)
    {
        QLOGD("%s, %d not init:%d\n", __func__, __LINE__, format);
        return QOSA_OK;
    }

    // 释放队列资源
    // 遍历free_que队列，释放其中的消息
    frame_msg_t msg;
    while (qosa_msgq_wait(frame_queue[index].free_que, (qosa_uint8_t*)&msg, sizeof(frame_msg_t), QOSA_NO_WAIT) == QOSA_OK)
    {
        if (msg.frame)
        {
            frame_buffer_t *frame = (frame_buffer_t *)msg.frame;
            // 根据图像格式选择合适的释放函数
            switch (format)
            {
                case IMAGE_MJPEG:
                case IMAGE_H264:
                    frame_buffer_encode_free(frame);
                    break;
                case IMAGE_YUV:
                    frame_buffer_display_free(frame);
                    break;
                default:
                    // 如果格式未知，使用默认释放函数
                    QLOGW("%s, %d unknown format:%d\n", __func__, __LINE__, format);
                    break;
            }
        }
    }

    // 遍历ready_que队列，释放其中的消息
    while (qosa_msgq_wait(frame_queue[index].ready_que, (qosa_uint8_t*)&msg, sizeof(frame_msg_t), QOSA_NO_WAIT) == QOSA_OK)
    {
        if (msg.frame)
        {
            frame_buffer_t *frame = (frame_buffer_t *)msg.frame;
            // 根据图像格式选择合适的释放函数
            switch (format)
            {
                case IMAGE_MJPEG:
                case IMAGE_H264:
                    frame_buffer_encode_free(frame);
                    break;
                case IMAGE_YUV:
                    frame_buffer_display_free(frame);
                    break;
                default:
                    // 如果格式未知，使用默认释放函数
                    QLOGW("%s, %d unknown format:%d\n", __func__, __LINE__, format);
                    break;
            }
        }
    }

    qosa_msgq_delete(frame_queue[index].free_que);
    qosa_msgq_delete(frame_queue[index].ready_que);

    // 重置frame_queue结构
    frame_queue[index].count = 0;
    frame_queue[index].format = IMAGE_UNKNOW; // 假设存在IMAGE_NONE枚举值

    return QOSA_OK;
}

/**
 * @brief 释放所有frame_queue数据结构
 * 
 * @return bk_err_t 释放结果
 */
int frame_queue_deinit_all(void)
{
    // 释放所有格式的frame_queue
    frame_queue_deinit(IMAGE_MJPEG);
    frame_queue_deinit(IMAGE_H264);
    frame_queue_deinit(IMAGE_YUV);

    return QOSA_OK;
}

/**
 * @brief 清空所有frame_queue的ready队列
 * 
 * @return bk_err_t 操作结果
 */
int frame_queue_clear_all(void)
{
    int index = 0;
    frame_msg_t msg;

    // 遍历所有frame_queue
    for (index = 0; index < FB_LIST_MAX_COUNT; index++)
    {
        // 检查是否已经初始化
        if (frame_queue[index].count == 0)
        {
            continue;
        }

        // 遍历ready_que队列，释放其中的所有frame
        while (qosa_msgq_wait(frame_queue[index].ready_que, (qosa_uint8_t*)&msg, sizeof(frame_msg_t), QOSA_NO_WAIT) == QOSA_OK)
        {
            if (msg.frame)
            {
                frame_buffer_t *frame = (frame_buffer_t *)msg.frame;
                image_format_t format = frame_queue[index].format;

                // 直接调用frame_queue_free释放frame
                frame_queue_free(format, frame);
            }
        }

        QLOGI("%s, clear ready queue for format:%d\n", __func__, frame_queue[index].format);
    }

    return QOSA_OK;
}

/**
 * @brief 从frame_queue中申请一个frame_buffer
 * 
 * @param format 图像格式
 * @param size 申请的frame大小
 * @return frame_buffer_t* 申请到的frame_buffer，如果申请失败则返回NULL
 */
frame_buffer_t *frame_queue_malloc(image_format_t format, uint32_t size)
{
    int index = -1;
    frame_msg_t msg;
    frame_buffer_t *frame = NULL;
    
    // 获取对应格式的索引
    index = get_frame_buffer_list_index(format);
    if (index < 0 || index >= FB_LIST_MAX_COUNT)
    {
        QLOGE("%s, %d index:%d\n", __func__, __LINE__, index);
        return NULL;
    }

    // 检查是否已经初始化
    if (frame_queue[index].count == 0)
    {
        QLOGD("%s, %d not init:%d\n", __func__, __LINE__, format);
        return NULL;
    }

    // 从free_que中获取消息
    if (qosa_msgq_wait(frame_queue[index].free_que, (qosa_uint8_t*)&msg, sizeof(frame_msg_t), QOSA_NO_WAIT) == QOSA_OK)
    {
        // 根据图像格式选择合适的申请函数
        switch (format)
        {
            case IMAGE_MJPEG:
            case IMAGE_H264:
                frame = frame_buffer_encode_malloc(size);
                break;
            case IMAGE_YUV:
                frame = frame_buffer_display_malloc(size);
                break;
            default:
                // 如果格式未知，返回NULL
                QLOGW("%s, %d unknown format:%d\n", __func__, __LINE__, format);
                // 将消息放回队列
                qosa_msgq_release(frame_queue[index].free_que, sizeof(frame_msg_t), (qosa_uint8_t *)&msg, QOSA_NO_WAIT);
                return NULL;
        }

        // 如果申请frame失败，将消息放回队列
        if (frame == NULL)
        {
            QLOGW("%s, %d malloc frame fail\n", __func__, __LINE__);
            // 将消息放回队列
            qosa_msgq_release(frame_queue[index].free_que,sizeof(frame_msg_t), (qosa_uint8_t *)&msg, QOSA_NO_WAIT);
        }
    }

    // 如果是从JPEG或者YUV格式，可以从ready_que中取一个
    if (frame == NULL && (format == IMAGE_MJPEG || format == IMAGE_YUV))
    {
        if (qosa_msgq_wait(frame_queue[index].ready_que, (qosa_uint8_t*)&msg, sizeof(frame_msg_t), QOSA_NO_WAIT) == QOSA_OK)
        {
            frame = (frame_buffer_t *)msg.frame;
        }
    }

    if (frame == NULL)
    {
        return NULL;
    }

    frame->type = 0;
    frame->fmt = format;
    frame->crc = 0;
    frame->timestamp = 0;
    frame->width = 0;
    frame->height = 0;
    frame->length = 0;
    frame->sequence = 0;
    frame->h264_type = 0;

    return frame;
}

/**
 * @brief 从frame_queue的ready队列中获取一个frame_buffer
 * 
 * @param format 图像格式
 * @param timeout 超时时间（毫秒）
 * @return frame_buffer_t* 获取到的frame_buffer，如果获取失败则返回NULL
 */
frame_buffer_t *frame_queue_get_frame(image_format_t format, uint32_t timeout)
{
    int index = -1;
    frame_msg_t msg;
    frame_buffer_t *frame = NULL;

    // 获取对应格式的索引
    index = get_frame_buffer_list_index(format);
    if (index < 0 || index >= FB_LIST_MAX_COUNT)
    {
        QLOGE("%s, %d index:%d\n", __func__, __LINE__, index);
        return NULL;
    }

    // 检查是否已经初始化
    if (frame_queue[index].count == 0)
    {
        QLOGD("%s, %d not init:%d\n", __func__, __LINE__, format);
        return NULL;
    }

    // 从ready_que中获取消息
    if (qosa_msgq_wait(frame_queue[index].ready_que, (qosa_uint8_t*)&msg, sizeof(frame_msg_t), timeout) == QOSA_OK)
    {
        frame = (frame_buffer_t *)msg.frame;
        return frame;
    }

    // 如果获取失败，则返回空
    return NULL;
}

/**
 * @brief 将frame_buffer放回ready_que队列
 * 
 * @param format 图像格式
 * @param frame 要放回队列的frame_buffer
 * @return bk_err_t 操作结果
 */
int frame_queue_complete(image_format_t format, frame_buffer_t *frame)
{
    int index = -1;
    frame_msg_t msg;

    // 获取对应格式的索引
    index = get_frame_buffer_list_index(format);
    if (index < 0 || index >= FB_LIST_MAX_COUNT)
    {
        QLOGE("%s, %d index:%d\n", __func__, __LINE__, index);
        return BK_FAIL;
    }

    // 检查是否已经初始化
    if (frame_queue[index].count == 0)
    {
        QLOGD("%s, %d not init:%d\n", __func__, __LINE__, format);
        return BK_FAIL;
    }

    // 构造消息
    msg.frame = (uint32_t)frame;

    // 将消息放入ready_que队列
    if (qosa_msgq_release(frame_queue[index].ready_que, sizeof(frame_msg_t), (qosa_uint8_t *)&msg, QOSA_NO_WAIT) != QOSA_OK)
    {
        QLOGE("%s, %d rtos_push_to_queue fail\n", __func__, __LINE__);
        // 根据图像格式选择合适的释放函数
        frame_queue_free(format, frame);
        return QOSA_ERROR_GENERAL;
    }

    return QOSA_OK;
}

/**
 * @brief 根据图像格式释放frame_buffer，并将消息发送到free_que
 * 
 * @param format 图像格式
 * @param frame 要释放的frame_buffer
 * @return void
 */
void frame_queue_free(image_format_t format, frame_buffer_t *frame)
{
    int index = -1;
    frame_msg_t msg;

    // 获取对应格式的索引
    index = get_frame_buffer_list_index(format);
    if (index < 0 || index >= FB_LIST_MAX_COUNT)
    {
        QLOGE("%s, %d index:%d\n", __func__, __LINE__, index);
        return;
    }

    // 检查是否已经初始化
    if (frame_queue[index].count == 0)
    {
        QLOGD("%s, %d not init:%d\n", __func__, __LINE__, format);
        return;
    }

    // 根据图像格式选择合适的释放函数
    switch (format)
    {
        case IMAGE_MJPEG:
        case IMAGE_H264:
            frame_buffer_encode_free(frame);
            break;
        case IMAGE_YUV:
            frame_buffer_display_free(frame);
            break;
        default:
            // 如果格式未知，使用默认释放函数
            QLOGW("%s, %d unknown format:%d\n", __func__, __LINE__, format);
            return;
    }

    // 构造消息
    msg.frame = 0; // 释放frame后，消息中的frame指针应为NULL

    // 将消息放入free_que队列
    if (qosa_msgq_release(frame_queue[index].free_que, sizeof(frame_msg_t), (qosa_uint8_t *)&msg, QOSA_NO_WAIT) != QOSA_OK)
    {
        QLOGE("%s, %d rtos_push_to_queue fail\n", __func__, __LINE__);
    }
}
