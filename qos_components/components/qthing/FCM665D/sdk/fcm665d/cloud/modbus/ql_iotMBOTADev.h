/*************************************************************************
 * @author: 郏阔 Laili.Jia
 * @version: V1.0.0
 * @date:  2023-09-06
 * @brief: dmp OTA,适配DMP2.2.0
 * @other:
 ***************************************************************************/

#ifndef _QL_IOT_MB_OTA_DEV_H_
#define _QL_IOT_MB_OTA_DEV_H_

#include "quos_config.h"

#if (1 == CONFIG_CLOUD_ENABLE_MODBUS) && (1 == CONFIG_CLOUD_ENABLE_MODBUS_OTA)

/**************************************************************************
 * @brief 升级计划中目标版本号发送给从机
 * @param [in] fileSize 升级文件大小
 * @param [in] fileCrc 升级文件crc值
 * @param [in] md5Value 文件MD5校验值
 * @retval 
 * @note 
 ***************************************************************************/
void Ql_iotMBOTAStartNotifySlave(quint32_t fileSize, quint32_t fileCrc, quint8_t *md5Value);

/**************************************************************************
 * @brief 升级计划中目标版本号发送给从机
 * @param [in] tagetVer 目标版本号
 * @param [in] sourceVer 源版本号
 * @retval 
 * @note 
 ***************************************************************************/
void Ql_iotMBOTAPlanNotifySlave(quint8_t *tagetVer, quint8_t *sourceVer);

/**************************************************************************
 * @brief 获取当前从机地址软件版本号
 * @param [in] slaverAddr 从机地址
 * @param [in] uartPort 从机所在
 * @retval 
 * @note 
 ***************************************************************************/
void Ql_iotMBOTASlaveVerGet(quint8_t uartPort, quint8_t slaveAddr);

#endif /* 1 == CONFIG_CLOUD_ENABLE_MODBUS && 1 == CONFIG_CLOUD_ENABLE_MODBUS_OTA */
#endif /* _QL_IOT_MB_OTA_DEV_H_ */
