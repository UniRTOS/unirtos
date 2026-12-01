/*****************************************************************/ /**
* @file qosa_adc_internel.h
* @brief
* @author Amos.yao@quectel.com
* @date 2025-09-1
*
* @copyright Copyright (c) 2023 Quectel Wireless Solution, Co., Ltd.
* All Rights Reserved. Quectel Wireless Solution Proprietary and Confidential.
*
* @par EDIT HISTORY FOR MODULE
* <table>
* <tr><th>Date <th>Version <th>Author <th>Description
* <tr><td>2025-09-1 <td>1.0 <td>harry.Li <td> Init
* </table>
**********************************************************************/

#ifndef __QOSA_ADC_INTERNEL_H__
#define __QOSA_ADC_INTERNEL_H__

#include "qosa_adc.h"
/* EIGEN header: adcCallback_t used by qosa_adc_info_t */
#include "adc.h"

/*===========================================================================
 *  Struct/Enum
 ==========================================================================*/

typedef struct
{
    qosa_uint16_t  channel_id;  //用于记录EIGEN平台原始通道ID(QL_ADC0_CHANNEL_ID/QL_ADC1_CHANNEL_ID/QL_ADC_THERMAL_CHANNEL_ID/QL_ADC_VBAT_CHANNEL_ID)
    qosa_uint32_t  divr;        //分压系数
    adcCallback_t cb;          //获取结果后用于返回结果的CallBack
} qosa_adc_info_t;

typedef enum
{
    QOSA_CHANNEL_ADC0 = 0,
    QOSA_CHANNEL_ADC1 = 1,
    QOSA_CHANNEL_THERMAL = 2,
    QOSA_CHANNEL_VBAT = 3,
    QOSA_CHANNEL_ADC2 = 4,
    QOSA_CHANNEL_ADC3 = 5,
    QOSA_CHANNEL_MAX,
} qosa_adc_chan_id_e;

/**
 * @brief 获取对应的adc通道配置
 *
 * @param[in] qosa_adc_chan_id_e channel_id
 *          - ADC通道
 *
 * @return qosa_adc_info_t *
 *          - ADC通道配置
 */
qosa_adc_info_t *qosa_adc_get_info(qosa_adc_chan_id_e channel_id);

/* 通道转换结果回调（定义于qosa_adc.c，供qosa_adc_info.c数组初始化引用） */
void qosa_adc_temp_callback(qosa_uint32_t result);
void qosa_adc_vbat_callback(qosa_uint32_t result);
void qosa_adc0_callback(qosa_uint32_t result);
void qosa_adc1_callback(qosa_uint32_t result);
void qosa_adc2_callback(qosa_uint32_t result);
void qosa_adc3_callback(qosa_uint32_t result);

/**
 * @brief 获取ADC可用通道数量（AT+QADC=? 动态上报用）
 *
 * @return qosa_uint8_t
 *          - ADC可用通道数量
 */
qosa_uint8_t qosa_adc_get_channel_num(void);

/**
 * @brief 获取ADC结果（获取ADC结果并计算真实值）
 *
 * @param[in] qosa_adc_chan_id_e channel_id
 *          - ADC通道号
 *
 * @param[out] int *adc_value
 *          - ADC结果值
 *
 * @return qosa_adc_errcode_e
 *          - 0：执行成功
 *          - other：错误码
 */
qosa_adc_errcode_e qosa_adc_get(qosa_adc_chan_id_e adc_id, int *adc_value);

#endif /* __QOSA_ADC_INTERNEL_H__ */
