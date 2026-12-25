/*************************************************************************
 * @author: 郏阔 Laili.Jia
 * @version: V1.0.0
 * @date:  2023-09-06
 * @brief: dmp OTA,适配DMP2.2.0
 * @other:
 ***************************************************************************/

#ifndef _QL_IOTMBOTA_H_
#define _QL_IOTMBOTA_H_

#include "quos_config.h"
#include "qth_ota.h"

#if (1 == CONFIG_CLOUD_ENABLE_MODBUS) && (1 == CONFIG_CLOUD_ENABLE_MODBUS_OTA)

#define QL_MODBUS_SLAVE_UPDATE_CHECK_TIMEOUT    (10)        /* 设置从机OTA超时检查时间10ms */
#define QL_MODBUS_SLAVE_REQUEST_OTA_TIMEOUT     (30 * 1000) /* 设备请求OTA超时时间 */
#define QL_MODBUS_SLAVE_CONFIRM_OTA_TIMEOUT     (30 * 1000) /* 设备确认OTA超时时间 */

enum
{
    QL_IOT_MB_SLAVE_TYPE_DIRECT = 0,    /* 直连版modbus从机 */
    QL_IOT_MB_SLAVE_TYPE_SUB,           /* 网关版modbus从机 */
};

enum
{
    QL_IOT_MB_OTA_STATUS_NOPLAN = 0,        /* 无升级计划 */
    QL_IOT_MB_OTA_STATUS_QUECRY_SLAVEVER,   /* 查询从机版本号 */
    QL_IOT_MB_OTA_STATUS_OTA_REQ,           /* 发起从机OTA请求 */
    QL_IOT_MB_OTA_STATUS_RECV_PLAN,         /* 收到OTA升级计划 */
    QL_IOT_MB_OTA_STATUS_SUBMIT_OTA,        /* 上报OTA确认升级 */
    QL_IOT_MB_OTA_STATUS_DOWNLOAD_START,    /* OTA开始下载 */
    QL_IOT_MB_OTA_STATUS_DOWNLOADING,       /* OTA下载中 */
    QL_IOT_MB_OTA_STATUS_UPDATE,            /* 从机进入更新中 */
};

typedef struct 
{
    quint8_t devNum;            /* 设备类型个数 */
    quint8_t devIndex;          /* 遍历设备类型序号 */
    quint8_t slaveNum;          /* 从机总个数 */
    quint8_t slaveIndex;        /* OTA检查从机序号 */
    quint8_t slaveAddr;         /* 当前检查OTA从机modbus地址 */
    quint8_t slavePort;         /* 从机所在串口号 */
    quint8_t slaveType;         /* 设备类型； */
    quint8_t checkFlag;         /* OTA状态检查标识; */
    quint8_t failCnt;           /* 失败次数 */

    quint8_t status;            /* 从机OTA升级状态； */
    quint8_t pieceSize;         /* OTA分片下载大小 */
    quint8_t *targetVer;        /* 从机升级目标版本号； */
    quint8_t *md5;              /* 文件MD5校验值 */
    quint32_t fileSize;         /* 从机升级文件大小； */
    quint32_t fileCrc;          /* 文件CRC校验值 */
    quint32_t startAddr;        /* 从机升级文件下载起始位置 */
    quint8_t *url;              /* 从机设计文件服务器地址； */
    quint8_t *subDk;            /* 从机设备Pk */
    quint8_t *subPk;            /* 从机设备DK */

    void *swTimer;              /* 定时器句柄 */
} QL_iotMBOTA_t;

extern QL_iotMBOTA_t g_Ql_iotMBOTA;

/**************************************************************************
 * @brief OTA检查定时器回调函数
 * @param [in] swTimer 定时器句柄
 * @retval 
 * @note 
 ***************************************************************************/
void Ql_iotMBOTACheckSwtimerCb(void *swTimer);

/**************************************************************************
 * @brief OTA模块初始化
 * @retval 
 * @note 
 ***************************************************************************/
void Ql_iotMBOTAInit(void);

#endif /* 1 == CONFIG_CLOUD_ENABLE_MODBUS && 1 == CONFIG_CLOUD_ENABLE_MODBUS_OTA */
#endif /* _QL_IOTMBOTA_H_ */
