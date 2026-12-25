/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.09.12
** @brief : the implements of gateway ota
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/
#ifndef __QTH_SUBOTA_H__
#define __QTH_SUBOTA_H__

#include "qth_ota.h"
#include "quos_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

#if (1 == CONFIG_CLOUD_ENABLE_GATEWAY)
/**
** @brief: Receive the OTA plan list issued by the DMP
** @param [in] planList: OTA plan list
** @param [in] count: Number of OTA plans
** @return: TRUE indicates permission to upgrade; FALSE indicates refusal to upgrade.
** @note: The list may contain one or more OTA plans.
**/
typedef qbool (*Qth_subOtaPlanCb_f)(const char *subPk, const char *subDk, Qth_otaPlan_t *planList, quint16_t count);

/**
** @brief: Receive the OTA plan list issued by the DMP.(Report results asynchronously using apis)
** @param [in] planList: OTA plan list
** @param [in] count: Number of OTA plans
** @return: none.
** @note: The list may contain one or more OTA plans,use 'Qth_otaPlanConfirm' to accept or refuse the upgrade plan.
**/
typedef void (*Qth_subOtaPlanExCb_f)(const char *subPk, const char *subDk, Qth_otaPlan_t *planList, quint16_t count);

/**
** @brief: OTA file download progress notification
** @param [in] identity: Component identifier
** @param [in] percent: Percentage of http download, range: 0~100
** @return: None
** @note: If you don't care about the download progress, you can not register this callback function. The download progress will be called back every 10%.
**/
typedef void (*Qth_subOtaDownloadCb_f)(const char *subPk, const char *subDk, char *identity, quint8_t percent);

/**
** @brief: OTA upgrade result notification
** @param [in] identity: Component identifier
** @param [in] result: Result equals 0 indicates successful upgrade, and non-zero returns the corresponding error code.
** @return: None
** @note: None
**/
typedef void (*Qth_subOtaResultCb_f)(const char *subPk, const char *subDk, char *identity, qbool result);

/**
** @brief: SOTA firmware information notification
** @param [in] identity: Component identifier
** @param [in] info: Firmware information
** @param [out] type: Firmware download type, by default downloaded by the module
** @return: TRUE indicates permission to upgrade; FALSE indicates refusal to upgrade.
** @note: None
**/
typedef qbool (*Qth_subOtaInfoCb_f)(const char *subPk, const char *subDk, char *identity, Qth_otaInfo_t *info, Qth_otaDownType_e *type);

/**
** @brief: SOTA firmware fragment notification
** @param [in] identity: Component identifier
** @param [in] offset: Fragment offset
** @param [in] data: Fragment content
** @param [in] dataLen: Fragment size
** @return: TRUE indicates that the MCU writes to flash successfully; FALSE indicates that the MCU fails to write to flash.
** @note: This callback function is triggered only when the return value of Qth_sotaInfoCb_f is TRUE.
**/
typedef qbool (*Qth_subOtaFileCb_f)(const char *subPk, const char *subDk, char *identity, quint32_t offset, quint8_t *data, quint32_t dataLen);

typedef struct
{
    Qth_subOtaPlanCb_f planCb;         /* Required */
    Qth_subOtaPlanExCb_f planExCb;     /* Required, planCb and planCb_ex can only choose one of them */
    Qth_subOtaDownloadCb_f downloadCb; /* Optional */
    Qth_subOtaResultCb_f resultCb;     /* Required */
    Qth_subOtaInfoCb_f infoCb;         /* Required */
    Qth_subOtaFileCb_f fileCb;         /* Optional, by default downloaded by the module */
} Qth_subOtaCb_t;

/**
** @brief : Sub-device version number update
** @param [in] subPk: ProductKey generated when a product is created on Developer Center.
** @param [in] subDk: Unique identifier of the sub-device.
** @param [in] subVer: Sub-device version number
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: This API is used to set the version number of the sub-device. It should be called after the sub-device goes online or upgrades successfully. The device must be online when calling, otherwise an error will occur.
**/
oprt_ret Qth_subOtaUpdateVer(const char *subPk, const char *subDk, const char *subVer);

/**
** @brief : Request a sub-device OTA upgrade from Developer Center
** @param [in] subPk: ProductKey generated when a product is created on Developer Center.
** @param [in] subDk: Unique identifier of the sub-device.
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: Before using this API, you must first use Qth_subOtaUpdateVer to set the device's version number.
**/
oprt_ret Qth_subOtaReq(const char *subPk, const char *subDk);

#endif /* CONFIG_CLOUD_ENABLE_GATEWAY */

#ifdef __cplusplus
}
#endif

#endif /* __QTH_SUBOTA_H__ */
