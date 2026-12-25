/*************************************************************************
 * @author: 郏阔 Laili.Jia
 * @version: V1.0.0
 * @date:  2023-09-06
 * @brief: dmp OTA,适配DMP2.2.0
 * @other:
 ***************************************************************************/

#ifndef _QL_IOT_MB_OTA_PLANT_H_
#define _QL_IOT_MB_OTA_PLANT_H_

#include "ql_iotMBOTA.h"

#if (1 == CONFIG_CLOUD_ENABLE_MODBUS) && (1 == CONFIG_CLOUD_ENABLE_MODBUS_OTA)

enum
{
    QL_IOT_MB_OTA_ACTION_REFUSED = 0,
    QL_IOT_MB_OTA_ACTION_SUBMIT = 1,
    QL_IOT_MB_OTA_ACTION_MAX,
};

#if (1 == CONFIG_CLOUD_ENABLE_GATEWAY)
/**************************************************************************
 * @brief 收到子设备升级计划
 * @param [in] planInfo 升级计划信息 
 * @param [in] subPk 子设备pk
 * @param [in] subDk 子设备dk
 * @retval 是否为从机OTA，若为从机OTA则是否确认升级由从机确认，应用层则不需要确认或拒绝升级
 * @note 
 ***************************************************************************/
qbool Ql_iotMBOTASubDevPlanRecv(const quint8_t *subPk, const quint8_t *subDk, Qth_otaPlan_t *planInfo);

/**************************************************************************
 * @brief 收到子设备url
 * @param [in] urlInfo url信息 
 * @param [in] subPk 子设备pk
 * @param [in] subDk 子设备dk
 * @retval 检查是否为从机OTA信息
 * @note 
 ***************************************************************************/
qbool Ql_iotMBOTASubDevUrlRecv(const quint8_t *subPk, const quint8_t *subDk, Qth_otaInfo_t *urlInfo);
/**************************************************************************
 * @brief 收到子设备目标版本号
 * @param [in] urlInfo url信息 
 * @param [in] subPk 子设备pk
 * @param [in] subDk 子设备dk
 * @retval 检查是否为从机OTA信息
 * @note 
 ***************************************************************************/
qbool Ql_iotMBOTASubDevTargetVersionRecv(const quint8_t *subPk, const quint8_t *subDk, Qth_otaInfo_t *urlInfo);

#endif /* CONFIG_CLOUD_ENABLE_GATEWAY */

/**************************************************************************
 * @brief OTA升级确认定时器回调函数
 * @param [in] swTimer 定时器句柄
 * @retval 
 * @note 
 ***************************************************************************/
void Ql_iotMBOTAActionTimerCb(void *swTimer);

/**************************************************************************
 * @brief OTA请求升级定时器回调函数
 * @param [in] swTimer 定时器句柄
 * @retval 
 * @note 
 ***************************************************************************/
void Ql_iotMBOTAReqTimerCb(void *swTimer);

/**************************************************************************
 * @brief APP通知收到升级计划
 * @param [in] planInfo 升级计划信息 
 * @retval 是否为从机OTA，若为从机OTA则是否确认升级由从机确认，应用层则不需要确认或拒绝升级
 * @note 
 ***************************************************************************/
qbool Ql_iotMBOTAPlanRecv(Qth_otaPlan_t *planInfo);

/**************************************************************************
 * @brief APP通知收到url
 * @param [in] urlInfo url信息 
 * @retval 检查是否为从机OTA信息
 * @note 
 ***************************************************************************/
qbool Ql_iotMBOTAUrlRecv(char *identity, Qth_otaInfo_t *urlInfo);
#endif /* 1 == CONFIG_CLOUD_ENABLE_MODBUS && 1 == CONFIG_CLOUD_ENABLE_MODBUS_OTA */
#endif /* _QL_IOT_MB_OTA_DEV_H_ */
