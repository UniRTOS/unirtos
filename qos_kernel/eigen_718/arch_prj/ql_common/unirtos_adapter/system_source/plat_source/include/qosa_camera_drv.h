/*****************************************************************/ /**
* @file qosa_camera_drv.h
* @brief
* @author bronson.zhan@quectel.com
* @date 2025-06-04
*
* @copyright Copyright (c) 2023 Quectel Wireless Solution, Co., Ltd.
* All Rights Reserved. Quectel Wireless Solution Proprietary and Confidential.
*
* @par EDIT HISTORY FOR MODULE
* <table>
* <tr><th>Date <th>Version <th>Author <th>Description"
* <tr><td>2025-06-04 <td>1.0 <td>Bronson.Zhan <td> Init
* </table>
**********************************************************************/
#ifndef __QOSA_CAMERA_DRV_H__
#define __QOSA_CAMERA_DRV_H__

#include "qosa_def.h"
#include "qosa_sys.h"
#include "qosa_iic.h"
#include "qosa_camera.h"
/* EIGEN header */
#include "cameraDrv.h"
#include "cspi.h"

/*===========================================================================
  *  Struct/Enum
  ===========================================================================*/

/** \brief List of Camera resolution ratio */
typedef enum
{
    CAM_8W_ONLY_Y,
    CAM_8W_YUV_422,
    CAM_30W_ONLY_Y,
    CAM_30W_YUV_422
} qosa_camera_resolution_ratio_e;

typedef struct
{
    const char *name; /*!< Camera型号名称 */
    qosa_uint16_t camera_default_width;  /*!<  默认单帧宽度 */
    qosa_uint16_t camera_default_height; /*!<  默认单帧长度 */

    qosa_i2c_channel_e i2c_channel;      /*!< 控制i2c通道 */
    qosa_i2c_mode_e    i2c_mode;         /*!< 控制i2c通道速率 */
    qosa_uint8_t       i2c_sensor_id[2]; /*!< 控制i2c识别ID */
    qosa_uint8_t       i2c_addr;         /*!< 控制i2c地址 */

    qosa_camera_fps_e camera_fps;       /*控制帧率*/
    camFrequence_e camera_frequence; /*!< CSPI 速率配置*/

    qosa_uint16_t camera_image_max_width;  /*!< 单帧最大宽度 */
    qosa_uint16_t camera_image_max_height; /*!< 单帧最大高度 */

    qosa_uint8_t camera_image_output_format; /*!< 控制malloc 存储图像的的内存大小 */

    camResolution_e camera_dma_chain_cnt; /*!<  CSPI DMA描述符链表的数量 一个描述符固定单次搬运数据7.5k（原厂底层设置不开源），完成所有DMA搬运链表的任务，产生DMA完成中断*/

    qosa_camera_resolution_ratio_e camera_resolution_ratio; /*!< Camera分辨率配置 */

    camParamCfg_t cspiConfig; /*!< Camera驱动配置 */
} qosa_camera_info_t;

typedef struct
{
    qosa_bool_t (*camera_open)(qosa_camera_channel_e camera_no);
    void (*camera_close)(qosa_camera_channel_e camera_no);
    qosa_bool_t (*camera_get_id)(qosa_uint8_t *data, qosa_uint8_t len);
    qosa_camera_info_t *(*camera_get_info)(void);
    void (*camera_set_info)(qosa_camera_info_t *cam_info);
} qosa_camera_cb_t;

typedef struct
{
    qosa_uint8_t regAddr; /*!<  I2C寄存器地址 */
    qosa_uint8_t regVal;  /*!<  I2C寄存器配置值  */
} qosa_camera_i2c_reg_t;

typedef struct
{
    qosa_uint8_t colScaleRatio; /*!< 列缩放比例 */
    qosa_uint8_t rowScaleRatio; /*!< 行缩放比例 */
} qosa_camera_ratio_cfg_t;

typedef struct
{
    qosa_uint16_t                 camera_width;  /*!<  配置的Camera宽度 */
    qosa_uint16_t                 camera_height; /*!<  配置的Camera高度 */
    qosa_camera_ratio_cfg_t ratio_cfg;     /*!<  CSPI 比例寄存器配置 */
} qosa_camera_image_size_cfg_t;
#endif /* __QOSA_CAMERA_DRV_H__ */
