/**
 * @file ql_os.h
 * 
 * @details
 * 
 * @copyright Copyright (c) 2024
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date        <th>Version  <th>Author    <th>Description
 * <tr><td>2024/03/28  <td>0.0.1    <td>ZhangYuan <td>创建初始版本
 * </table>
 * 
 */

#ifndef __QL_OS_H
#define __QL_OS_H

#ifdef __cplusplus
extern "C"
{
#endif


// #include "FreeRTOSConfig.h"

#include <stdint.h>
#include "FreeRTOS.h"
#include "v10/rtos_impl.h"
#include "portable.h"
#include "ql_type.h"
#include "os/mem.h"

/// @brief 定义任务数据类型
typedef VOID* ql_task_t;
/// @brief 定义信号量数据类型
typedef VOID* ql_sem_t;
/// @brief 定义互斥信号量数据类型
typedef VOID* ql_mutex_t;
/// @brief 定义队列数据类型
typedef VOID* ql_queue_t;
/// @brief 定义事件组数据类型
typedef VOID* ql_event_group_t;

/// @brief 定义软件定时器回调函数数据类型
typedef VOID (*timer_handle_t)(VOID*);

/// @brief 定义软件定时器数据类型
typedef struct 
{
    VOID *handle;               /**< 定时器句柄，这个根据适配的RTOS系统决定 */
    timer_handle_t function;    /**< 软件定时器的回调函数 */
    VOID *arg;                  /**< 需要传入回调函数的参数，可以设置为 NULL */
    qBOOL is_oneshot;            /**< 是否为一次性定时器，qTRUE:表示一次性*/
}ql_timer_t;

/// @brief 
typedef enum{
    QL_OS_OK                        = QL_RET_OK,
    QL_OS_TASK_CREATE_FAIL          = 1,
    QL_OS_TASK_ERROR_ISR,


    QL_OS_SEMAPHORE_CREATE_FAIL,
    QL_OS_SEMAPHORE_DELETE_FAIL,

    QL_OS_MUTEX_CREATE_FAIL,

    QL_OS_QUEUE_CREATE_FAIL,

    QL_OS_TIMER_CREATE_FAIL,
    QL_OS_TIMER_START_FAIL,
    QL_OS_TIMER_STOP_FAIL,
    QL_OS_TIMER_DELETE_FAIL,
    QL_OS_TIMER_CHANGE_PERIOD_FAIL,

    QL_OS_EVENT_GROUP_CREATE_FAIL,

}ql_os_error_e;

/// @brief 超时枚举类型
typedef enum
{
    QL_WAIT_FOREVER         = 0xFFFFFFFFUL,   /**< 永不退出等待 */
    QL_NO_WAIT              = 0,              /**< 不进行等待，立即退出 */
    QL_OS_WAIT_FOREVER      = 0xFFFFFFFFUL,   /**< 永不退出等待 */
    QL_OS_NO_WAIT           = 0               /**< 不进行等待，立即退出 */
}ql_wait_t;

/// @brief 定义时间长度数据类型
typedef struct 
{
    UINT32 sec;     /**< 需要设置的秒数 */
    UINT32 msec;    /**< 需要设置的毫秒数*/
}ql_timeval_t;


/// @brief 定义任务优先级枚举类型,最大支持到32级优先级，数值月大优先级越高
typedef enum{
    QL_OS_TSKIDLE_PRIORITY = 0U,
    QL_OS_TSKLOW_PRIORITY,
    QL_OS_TSKMID_PRIORITY,
    QL_OS_TSKMAX_PRORITY    = 31U
}ql_os_task_priority_e;

/**
 * @brief 任务创建接口
 * 
 * @param task_ref 指向任务句柄的指针,可以参考 @link ql_task_t @endlink
 * @param stack_size 设置任务的栈空间大小，单位：WORD，也就是4字节为单位(一般在32bit mcu中 1word = 4bytes)    
 * @param priority 设置任务优先级，优先级的数值越小越其优先级越低，此外优先级最大支持到32级，也就是 0 ～ 31的取值范围
 * @param task_name 任务名字，最大长度不超过64个字节，如果不需要设置，可以设置为：NULL
 * @param task_entry 任务入口函数
 * @param argv 需要传递给任务入口函数的参数，可以设置为：NULL
 * @return QL_RET 是否创建成功
 *  @retval QL_RET_OK 创建成功 
 * 
 */
QL_RET ql_os_task_create(   
    ql_task_t *task_ref,
    UINT32 stack_size,
    UINT8 priority,
    CHAR* task_name,
    VOID (*task_entry)(VOID *),
    VOID *argv
);

/**
 * @brief 任务删除接口
 * 
 * @param task_ref 任务句柄 @link ql_task_t @endlink
 * @return QL_RET 是否删除成功
 *  @retval QL_RET_OK 删除成功
 */
QL_RET ql_os_task_delete(
    ql_task_t task_ref
);

/**
 * @brief 任务挂起
 * 
 * @param task_ref 任务句柄 @link ql_task_t @endlink
 * @return QL_RET 任务挂起结果
 *  @retval QL_RET_OK 挂起成功
 */
QL_RET ql_os_task_suspend(
    ql_task_t task_ref
);

/**
 * @brief 任务唤醒
 * 
 * @param task_ref 任务句柄 @link ql_task_t @endlink
 * @return QL_RET 任务唤醒结果
 *  @retval QL_RET_OK 唤醒成功
 */
QL_RET ql_os_task_resume(
    ql_task_t task_ref
);

/**
 * @brief 获取当前任务的句柄
 * 
 * @param task_ref task_ref 指向任务句柄指针 @link ql_task_t @endlink
 * @return QL_RET 获取是否成功
 *  @retval QL_RET_OK 获取成功
 * 
 * @attention 需要在任务的执行函数中调用，获取但前任务的句柄
 * 
 */
QL_RET ql_os_task_get_current_ref(
    ql_task_t *task_ref
);

/**
 * @brief 调整任务优先级
 * 
 * @param task_ref task_ref 任务句柄 @link ql_task_t @endlink
 * @param new_priority 设置任务优先级，优先级的数值越小越其优先级越低，此外优先级最大支持到32级，也就是 0 ～ 31的取值范围
 * @return QL_RET 
 *  @retval QL_RET_OK 设置成功
 */
QL_RET ql_os_task_priority_change(
    ql_task_t task_ref,
    UINT8 new_priority
);

/**
 * @brief 毫秒级延时
 * 
 * @param ms 延时时间，或者休眠时间
 * @return VOID 
 * 
 * @note 此函数接口是需要有操作系统的支持，如果没有运行RTOS系统，此函数无法生效，且可能会异常。
 */
VOID ql_os_task_sleep_ms(UINT32 ms);

/**
 * @brief 秒级延时
 * 
 * @param ms 延时时间，或者休眠时间
 * @return VOID 
 * 
 * @note 此函数接口是需要有操作系统的支持，如果没有运行RTOS系统，此函数无法生效，且可能会异常。
 */
VOID ql_os_task_sleep_s(UINT32 s);

/**
 * @brief 
 * 
 * @param task_ref 
 * @param flags 
 * @return QL_RET 
 */
QL_RET ql_os_task_notify_set(ql_task_t task_ref, UINT32 flags);

/**
 * @brief 
 * 
 * @param timeout 
 * @return UINT32 
 */
UINT32 ql_os_task_notify_wait(UINT32 timeout);

/**
 * @brief 获取系统自启动以来的运行时间
 * 
 * @return UINT32 返回系统运行的时间，单位为：ms
 * 
 * @details 系统从任务启动调度开始运行的时间，可以看作系统自重启或者上电后运行的时间，单位为ms
 */
UINT32 ql_os_uptime_ms(VOID);

/**
 * @brief 系统进入临界区保护
 * 
 * @return QL_RET 
 * 
 * @note 此函数要和 @link ql_os_critical_exit @endlink 函数成配对使用
 */
QL_RET ql_os_critical_enter(VOID);

/**
 * @brief 系统退出临界区保护
 * 
 * @return QL_RET 
 * 
 * @note 此函数要和 @link ql_os_critical_enter @endlink 函数成配对使用
 * 
 */
QL_RET ql_os_critical_exit(VOID);

/**
 * @brief 创建信号量
 * 
 * @param sema_ref 信号量句柄 @link ql_sem_t @endlink
 * @param max_count     可以到达的最大计数值,需要大于等于1
 * @param initial_count 创建信号量时分配给信号量的计数值
 * @return QL_RET 
 *  @retval QL_RET_OK 信号量创建成功
 * 
 */
QL_RET ql_os_semaphore_create(
    ql_sem_t *sema_ref,
    UINT32 max_count,
    UINT32 initial_count
);

/**
 * @brief 获取信号量
 * 
 * @param sema_ref 信号量句柄,可以查看 @link ql_sem_t @endlink 
 * @param timeout 等待时间，单位为ms,另外可以查看 @link ql_wait_t @endlink
 * @return QL_RET 获取信号量是否成功
 *  @retval QL_RET_OK 获取信号量成功
 * 
 * @details 此函数可以直接在中断服务中使用，函数的实现已经作了是否在中断服务中调用的判断
 * 
 */
QL_RET ql_os_semaphore_wait(ql_sem_t sema_ref, UINT32 timeout);

/**
 * @brief 释放信号量
 * 
 * @param sema_ref sema_ref 信号量句柄 @link ql_sem_t @endlink
 * @return QL_RET 
 *  @retval QL_RET_OK 释放信号量成功
 * 
 * @details 此函数可以直接在中断服务中使用，函数的实现已经作了是否在中断服务中调用的判断
 * 
 */
QL_RET ql_os_semaphore_release(ql_sem_t sema_ref);

/**
 * @brief 获取信号量的值
 * 
 * @param sema_ref sema_ref 信号量句柄 @link ql_sem_t @endlink
 * @param cnt_ptr 指向用来存放信号量值的变量的指针
 * @return QL_RET 
 *  @retval QL_RET_OK 执行成功
 */
QL_RET ql_os_semaphore_get_cnt(ql_sem_t sema_ref, UINT32 *cnt_ptr);

/**
 * @brief 删除信号量
 * 
 * @param sema_ref sema_ref 信号量句柄 @link ql_sem_t @endlink
 * @return QL_RET 
 * @retval QL_RET_OK 执行成功
 */
QL_RET ql_os_semaphore_delete(ql_sem_t sema_ref);

/**
 * @brief 创建互斥信号量
 * 
 * @param mutex_ref 互斥锁句柄指针 @link ql_mutex_t @endlink
 * @return QL_RET 
 * @retval QL_RET_OK 互斥锁创建成功
 * 
 * 
 * 
 */
QL_RET ql_os_mutex_create(ql_mutex_t *mutex_ref);

/**
 * @brief 互斥锁上锁
 * 
 * @param mutex_ref 互斥锁句柄 @link ql_mutex_t @endlink
 * @return QL_RET 
 * @retval QL_RET_OK 上锁成功
 */
QL_RET ql_os_mutex_lock(ql_mutex_t mutex_ref);

/**
 * @brief 解锁互斥锁
 * 
 * @param mutex_ref 互斥锁句柄 @link ql_mutex_t @endlink
 * @return QL_RET 
 * @retval QL_RET_OK 互斥锁解锁成功
 */
QL_RET ql_os_mutex_unlock(ql_mutex_t mutex_ref);

/**
 * @brief 删除互斥锁
 * 
 * @param mutex_ref 互斥锁句柄 @link ql_mutex_t @endlink
 * @return QL_RET QL_RET_OK 互斥锁删除成功
 */
QL_RET ql_os_mutex_delete(ql_mutex_t mutex_ref);

/**
 * @brief 创建队列
 * 
 * @param msg_ref 队列句柄指针 @link ql_queue_t @endlink 
 * @param msg_size      队列中每个消息的最大长度，单位:byte
 * @param queue_length  队列最大长度，对应这队列可以存放item的数量
 * @return QL_RET 
 * @retval QL_RET_OK 队列创建成功
 */
QL_RET ql_os_queue_create(ql_queue_t *msg_ref, UINT32 msg_size, UINT32 queue_length);

/**
 * @brief 获取队列中的消息
 * 
 * @param[in] msg_ref 队列句柄 @link ql_queue_t @endlink 
 * @param[out] recv_msg 对来存放队列消息的接收区指针
 * @param[in] timeout 获取队列中消息的等待时间 @link ql_wait_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 从队列中获取消息成功
 * 
 */
QL_RET ql_os_queue_wait(ql_queue_t msg_ref, UINT8 *recv_msg, UINT32 timeout);

/**
 * @brief 向队列中发送消息
 * 
 * @param msg_ref msg_ref 队列句柄 @link ql_queue_t @endlink 
 * @param msg_ptr 需要发送至队列中的数据的指针地址
 * @param timeout 发送消息到队列中时的等待时间 @link ql_wait_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 消息发送成功
 */
QL_RET ql_os_queue_release(ql_queue_t msg_ref, UINT8 *msg_ptr, UINT32 timeout);

/**
 * @brief 向队列中发送消息并放在队列的前端
 * 
 * @param msg_ref msg_ref 队列句柄 @link ql_queue_t @endlink 
 * @param msg_ptr 需要发送至队列中的数据的指针地址
 * @param timeout 发送消息到队列中时的等待时间 @link ql_wait_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 消息发送成功
 * 
 * @details 此接口一般用于消息需要优先处理的情况，此时可以调用次接口，将该消息插队到队列最前端，在下一次获取队列的时候进行处理。
 */
QL_RET ql_os_queue_post_front(ql_queue_t msg_ref, UINT8 *msg_ptr, UINT32 timeout);

/**
 * @brief 删除队列
 * 
 * @param msg_ref msg_ref 队列句柄 @link ql_queue_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 队列删除成功
 */
QL_RET ql_os_queue_delete(ql_queue_t msg_ref);



/**
 * @brief 创建软件定时器
 * 
 * @param timer_ref 软件定时器句柄指针 @link ql_timer_t @endlink 
 * @param period 定时器周期，单位为：ms
 * @param callback_routine 定时器回调处理函数
 * @param argv 需要传递给定时器回调函数的参数的指针，可以设置为：NULL
 * @param is_oneshot 是否重载定时器
 * @return QL_RET 
 * @retval QL_RET_OK 软件定时器创建成功
 * 
 */
QL_RET ql_os_timer_create(
    ql_timer_t *timer_ref,
    UINT32 period,
    VOID (*callback_routine)(VOID *),
    VOID *argv,
    qBOOL is_oneshot
);

/**
 * @brief 启动软件定时
 * 
 * @param timer_ref 软件定时器句柄 @link ql_timer_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 定时器启动成功
 */
QL_RET ql_os_timer_start(ql_timer_t timer_ref);

/**
 * @brief 停止软件定时器
 * 
 * @param timer_ref 软件定时器句柄 @link ql_timer_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 停止软件定时器成功
 */
QL_RET ql_os_timer_stop(ql_timer_t timer_ref);

/**
 * @brief 删除软件定时器
 * 
 * @param timer_ref 软件定时器句柄 @link ql_timer_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 删除软件定时器成功
 */
QL_RET ql_os_timer_delete(ql_timer_t timer_ref);

/**
 * @brief 更改软定时器定时周期
 * 
 * @param timer_ref 软件定时器句柄 @link ql_timer_t @endlink 
 * @param period 定时器周期，单位为ms
 * @return QL_RET 
 * @retval QL_RET_OK 执行成功
 */
QL_RET ql_os_timer_change_period(ql_timer_t timer_ref, UINT32 period);

/**
 * @brief 判断软定时器是否处在运行状态
 * 
 * @param timer_ref 软件定时器句柄 @link ql_timer_t @endlink 
 * @return qBOOL
 * @retval qTRUE 表示该定时器正在运行
 * @retval qFLASH 表示定时器未在运行
 */
qBOOL ql_os_timer_is_running(ql_timer_t timer_ref);



/**
 * @brief 创建事件组
 * 
 * @param event_group_ref 事件组句柄指针 @link ql_event_group_t @endlink
 * @return QL_RET 
 * @retval QL_RET_OK 创建成功
 */
QL_RET ql_os_event_group_create(ql_event_group_t *event_group_ref);

/**
 * @brief 删除事件组
 * 
 * @param event_group_ref 事件组句柄 @link ql_event_group_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 删除事件组成功
 */
QL_RET ql_os_event_group_delete(ql_event_group_t event_group_ref);

/**
 * @brief 获取事件组事件标志
 * 
 * @param event_group_ref 事件组句柄 @link ql_event_group_t @endlink 
 * @return UINT32 
 */
UINT32 ql_os_event_group_get_bits(ql_event_group_t event_group_ref);

/**
 * @brief 等待事件组事件
 * 
 * @param event_group_ref 事件组句柄 @link ql_event_group_t @endlink 
 * @param bits_wait_for 等待发生的事件组标志
 * @param clear_on_exit 退出时清除对应的事件标志位
 * @param wait_all_bits 等待所有的事件都发生
 * @param timeout 等待超时事件发生的超时事件 @link ql_wait_t @endlink 
 * @return @link UINT32 @endlink 事件组事件标志，每一个bit位代表一种事件
 */
UINT32 ql_os_event_group_wait_bits(
    ql_event_group_t event_group_ref,
    const UINT32 bits_wait_for,
    const qBOOL clear_on_exit,
    const qBOOL wait_all_bits,
    UINT32 timeout
);

/**
 * @brief 清除事件组的事件标志位
 * 
 * @param event_group_ref 事件组句柄 @link ql_event_group_t @endlink 
 * @param val 要清除的事件标志位
 * @return @link UINT32 @endlink 清除后的事件组状态
 * 
 */
UINT32 ql_os_event_group_clear_bits(ql_event_group_t event_group_ref, const UINT32 val);

/**
 * @brief 设置事件组的事件，相当于释放事件
 * 
 * @param event_group_ref 事件组句柄 @link ql_event_group_t @endlink 
 * @param val 要设置的事件标志位，每个bit位代表一种事件，将对应bit置1,则表示对应的事件发生
 * @return @link UINT32 @endlink 设置事件标志位后的事件组事件状态数据,可以来确认对应的事件是否设置成功
 */
UINT32 ql_os_event_group_set_bits(ql_event_group_t event_group_ref, const UINT32 val);

#ifdef __cplusplus
} /*"C" */
#endif

#endif
