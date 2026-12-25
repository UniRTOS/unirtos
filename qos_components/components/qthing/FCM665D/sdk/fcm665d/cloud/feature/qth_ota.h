/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.03.20
** @brief : the implements of ota data transmission
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_OTA_H__
#define __QTH_OTA_H__

#include "qth_link.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef enum
{
    QTH_OTA_TYPE_FOTA = 0,
    QTH_OTA_TYPE_SOTA = 1,
} Qth_otaType_e;

typedef enum
{
    QTH_OTA_STATUS_NOPLAN = 0,          /* 无升级计划 */
    QTH_OTA_STATUS_REVICEPLAN = 1,      /* 有升级计划 */
    QTH_OTA_STATUS_SUBMITOTA = 2,       /* 确认升级 */
    QTH_OTA_STATUS_REFUSEDOTA = 3,      /* 确认不升级 */
    QTH_OTA_STATUS_DOWNLOADWAIT = 4,    /* 等待下载 */
    QTH_OTA_STATUS_DOWNLOADING = 5,     /* 下载中 */
    QTH_OTA_STATUS_DOWNLOADERROR = 6,   /* 下载失败 */
    QTH_OTA_STATUS_TOKENERROR = 7,      /* 下载downloadToken过期 */
    QTH_OTA_STATUS_DOWNLOADSUCCESS = 8, /* 下载成功 */
    QTH_OTA_STATUS_UPDATING = 9,        /* 更新中 */
    QTH_OTA_STATUS_WAITINGRSP = 10,     /* 等待模组响应 */
    QTH_OTA_STATUS_UPDATESUCCESS = 11,  /* 更新成功 */
    QTH_OTA_STATUS_UPDATEERROR = 12,    /* 更新失败 */
} Qth_otaStatus_e;

typedef struct
{
    char *identity;      /* Component identifier */
    qint64_t type;       /* OTA type */
    char *srcVer;        /* Source version */
    char *dstVer;        /* Destination version */
    qint64_t minBattery; /* Minimum battery level */
    qint64_t minFlash;   /* Minimum flash space */
    qint64_t minSignal;  /* Minimum signal strength value */
} Qth_otaPlan_t;

typedef struct
{
    char *version;     /* Firmware version */
    char *fileMd5;     /* Firmware MD5 */
    char *fileCrc;     /* Firmware CRC */
    char *fileSha256;  /* Firmware SHA256 */
    char *fileUrl;     /* Firmware download link */
    qint64_t fileSize; /* Firmware size */
} Qth_otaInfo_t;

typedef enum
{
    QTH_SOTA_DOWN_TYPE_MODULE = 0,      /* Downloaded by the module */
    QTH_SOTA_DOWN_TYPE_MCU = 1,         /* Downloaded by the mcu */
}Qth_otaDownType_e;

typedef enum
{
    QTH_DEV_TYPE_GATEWAY = 0,      /* gateway dev */
    QTH_DEV_TYPE_SUB = 1,          /* sub bdev */
}Qth_otaDevType_e;

/**
** @brief: Receive the OTA plan list issued by the DMP.
** @param [in] planList: OTA plan list
** @param [in] count: Number of OTA plans
** @return: TRUE indicates permission to upgrade; FALSE indicates refusal to upgrade.
** @note: The list may contain one or more OTA plans.
**/
typedef qbool (*Qth_otaPlanCb_f)(Qth_otaPlan_t *planList, quint16_t count);

/**
** @brief: Receive the OTA plan list issued by the DMP.(Report results asynchronously using apis)
** @param [in] planList: OTA plan list
** @param [in] count: Number of OTA plans
** @return: none.
** @note: The list may contain one or more OTA plans,use 'Qth_otaPlanConfirm' to accept or refuse the upgrade plan.
**/
typedef void (*Qth_otaPlanExCb_f)(Qth_otaPlan_t *planList, quint16_t count);

/**
** @brief: OTA file download progress notification
** @param [in] identity: Component identifier
** @param [in] percent: Percentage of http download, range: 0~100
** @return: None
** @note: If you don't care about the download progress, you can not register this callback function. The download progress will be called back every 10%.
**/
typedef void (*Qth_otaDownloadCb_f)(char *identity, quint8_t percent);

/**
** @brief: OTA upgrade result notification
** @param [in] identity: Component identifier
** @param [in] result: Result equals 0 indicates successful upgrade, and non-zero returns the corresponding error code.
** @return: None
** @note: None
**/
typedef void (*Qth_otaResultCb_f)(char *identity, qbool result);

/**
** @brief: SOTA firmware information notification
** @param [in] identity: Component identifier
** @param [in] info: Firmware information
** @param [out] type: Firmware download type, by default downloaded by the module
** @return: TRUE indicates permission to upgrade; FALSE indicates refusal to upgrade.
** @note: None
**/
typedef qbool (*Qth_sotaInfoCb_f)(char *identity, Qth_otaInfo_t *info, Qth_otaDownType_e *type);

/**
** @brief: SOTA firmware fragment notification
** @param [in] identity: Component identifier
** @param [in] offset: Fragment offset
** @param [in] data: Fragment content
** @param [in] dataLen: Fragment size
** @return: TRUE indicates that the MCU writes to flash successfully; FALSE indicates that the MCU fails to write to flash.
** @note: This callback function is triggered only when the return value of Qth_sotaInfoCb_f is TRUE.
**/
typedef qbool (*Qth_sotaFileCb_f)(char *identity, quint32_t offset, quint8_t *data, quint32_t dataLen);

typedef struct
{
    Qth_otaPlanCb_f planCb;         /* Required, shared by FOTA and SOTA */
    Qth_otaPlanExCb_f planExCb;     /* Required, shared by FOTA and SOTA, planCb and planCb_ex can only choose one of them */
    Qth_otaDownloadCb_f downloadCb; /* Optional, shared by FOTA and SOTA */
    Qth_otaResultCb_f resultCb;     /* Required, shared by FOTA and SOTA */
    Qth_sotaInfoCb_f sotaInfoCb;    /* Optional, for SOTA only */
    Qth_sotaFileCb_f sotaFileCb;    /* Optional, for SOTA only */
} Qth_otaEventCb_t;

/**
** @brief : Requests OTA upgrade plan from Developer Center.
** @param : none
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_otaRequest(void);

/**
** @brief : Update OTA process version information.
** @param [in] type: gateway or subdev
** @param [in] identity: Component identifier
** @param [in] version: Component version
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_otaVersionCheck(Qth_otaDevType_e devType, const char *identity, const char *version);

/**
** @brief : report OTA status
** @param [in] status: OTA status
** @return : none
** @note : none
**/
void Qth_otaStatusReport(Qth_otaStatus_e status);

/**
** @brief : accept or refuse the upgrade plan.
** @param [in] action OTA upgrade operation
**                    0 Refuse the upgrade
**                    1 Confirm the upgrade
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_otaPlanConfirm(quint8_t action);

/**
** @brief: ota init
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_otaInit(void);

/**
** @brief: receive DMP OTA plan
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_otaRecvPlan(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: receive DMP firmware info
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_otaRecvFirmware(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: Set the mcu update timeout period
** @param [in] timeout: timeout, Unit millisecond
** @return: TRUE on success. FALSE on error
** @note: none
**/
qbool Qth_otaSetMcuUpdateTimeWait(quint32_t timeout);

#ifdef __cplusplus
}
#endif

#endif /* __QTH_OTA_H__ */
