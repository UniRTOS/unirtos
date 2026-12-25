/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.09.12
** @brief : the implements of gateway dev
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/
#ifndef __QTH_SUBDEV_H__
#define __QTH_SUBDEV_H__

#include "qth_ota.h"
#include "qth_config.h"
#include "qth_cmd.h"
#include "qth_link.h"
#include "qth_subOta.h"
#include "quos_twll.h"
#include "quos_time.h"
#include "quos_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

#if (1 == CONFIG_CLOUD_ENABLE_GATEWAY)

typedef enum
{
    QTH_SUBDEV_EVENT_AUTH = 0,    /* subDevice auth */
    QTH_SUBDEV_EVENT_LOGIN = 1,   /* subDevice login */
    QTH_SUBDEV_EVENT_LOGOUT = 2,  /* subDevice logout */
    QTH_SUBDEV_EVENT_UNAUTH = 3,  /* subDevice unauth */
    QTH_SUBDEV_EVENT_OFFLINE = 4, /* subDevice offline */
    QTH_SUBDEV_EVENT_RESET = 5,   /* subDevice reset */
} Qth_subDevEvent_e;

typedef enum
{
    QTH_SUBDEVSTATUS_OFFLINE = 1,
    QTH_SUBDEVSTATUS_ONLINE = 2,
    QTH_SUBDEVSTATUS_GO_OFFLINE = 3,
    QTH_SUBDEVSTATUS_GO_ONLINE = 4,
} Qth_subDevStatus_e;

typedef struct
{
    Quos_twll_t head;
    char pk[QTH_PK_MAXSIZE + 1];    /* product key*/
    char ps[QTH_PS_MAXSIZE + 1];    /* product secret*/
    char dk[QTH_DK_MAXSIZE + 1];    /* device key*/
    char ds[QTH_DS_MAXSIZE + 1];    /* device secret*/
    char ver[QTH_COMPVER_MAXSIZE];  /* device verison */
    Qth_subDevStatus_e status;      /* current status */
    Qth_linkDevAttr_t devAttr;      /* device attr */
} Qth_subDev_t;

/**
** @brief: dev event notification
** @param [in] event: dev event type
** @param [in] oprt_ret: Result equals 0 indicates successful upgrade, and non-zero returns the corresponding error code.
** @return: None
** @note: None
**/
typedef void (*Qth_subDevEventCb_f)(const char *subPk, const char *subDk, const char *subDs, Qth_subDevEvent_e event, oprt_ret result);

/**
** @brief: ttlv data recv notification
** @param [in] ttlvHead: ttlv request data
** @return: ttlv response data
** @note: None
**/
typedef void (*Qth_subTtlvRecvCb_f)(const char *subPk, const char *subDk, void *ttlvHead);

/**
** @brief: ttlv data read notification
** @param [in] id: ttlv id list
** @param [in] idNum: ttlv id num
** @return: ttlv response data
** @note: None
**/
typedef void *(*Qth_subTtlvReqCb_f)(const char *subPk, const char *subDk, quint16_t id[], quint32_t idNum);

/**
** @brief: trans data recv notification
** @param [in] pkgId: package Id
** @param [in] value: trans data value
** @param [in] valLen: trans data len
** @return: None
** @note: None
**/
typedef void (*Qth_subTransRecvCb_f)(const char *subPk, const char *subDk, quint8_t *value, quint32_t valLen);

typedef struct
{
    Qth_subDevEventCb_f devEventCb;
    Qth_subTtlvRecvCb_f ttlvRecvCb;
    Qth_subTtlvReqCb_f ttlvReqCb;
    Qth_subTransRecvCb_f transRecvCb;
    Qth_subOtaCb_t otaEventCb;
} Qth_subEventCb_t;

/**
** @brief : set subDev event callback
** @param [in] cb: callback
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_subDevSetEventCb(Qth_subEventCb_t cb);

/**
** @brief : get subDev event callback
** @param [out] cb: callback
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_subDevGetEventCb(Qth_subEventCb_t *cb);

/**
** @brief : Connects sub-device to gateway or authenticates sub-device.
* @param [in] subPk: ProductKey generated when a product is created on Developer Center.
* @param [in] subPs: ProductSecret generated when a product is created on Developer Center.
* @param [in] subDk: Unique identifier of the sub-device.
* @param [in] subDs: The device secret of the sub-device.
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_subDevConn(const char *subPk, const char *subPs, const char *subDk, const char *subDs);

/**
** @brief : Disconnects the sub-device from the gateway.
* @param [in] subPk: ProductKey generated when a product is created on Developer Center.
* @param [in] subDk:  Unique identifier of the sub-device.
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_subDevDisconn(const char *subPk, const char *subDk);

/**
** @brief : De-registers the sub-device.
** @param [in] subPk: ProductKey generated when a product is created on Developer Center.
** @param [in] subPs: ProductSecret generated when a product is created on Developer Center.
** @param [in] subDk:  Unique identifier of the sub-device.
** @param [in] subDs: The device secret of the sub-device.
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note:  Once the sub-device deregisters from the gateway, the old subDS is invalid. The sub-device needs to be authenticated again and a new subDS will be returned.
**/
oprt_ret Qth_subDevDeauth(const char *subPk, const char *subPs, const char *subDk, const char *subDs);

/**
** @brief: send tsl request
** @param [in] subPk: ProductKey generated when a product is created on Developer Center.
** @param [in] subDk:  Unique identifier of the sub-device.
** @param [in] mode: send mode
** @param [in] ttlvHead: send tsl head
** @param [out] pkgId: send package id, returns the currently sent message Id so that the final sent result can be compared in the callback function
** @param [in] sendCb: send callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: When the parameter mode is equal to 0, the success returned by the callback function only represents that the underlying socket has successfully sent data, and cannot ensure that the data has reached the other end.
**/
oprt_ret Qth_subDevSendTsl(const char *subPk, const char *subDk, Qth_sendMode_e mode, void *ttlvHead, quint16_t *pkgId, Qth_sendCb_f sendCb);

/**
** @brief: send transparent request
** @param [in] subPk: ProductKey generated when a product is created on Developer Center.
** @param [in] subDk:  Unique identifier of the sub-device.
** @param [in] mode: send mode
** @param [in] value: transparent data
** @param [in] valLen: data len
** @param [out] pkgId: send package id, returns the currently sent message Id so that the final sent result can be compared in the callback function
** @param [in] sendCb: send callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: When the parameter mode is equal to 0, the success returned by the callback function only represents that the underlying socket has successfully sent data, and cannot ensure that the data has reached the other end.
**/
oprt_ret Qth_subDevSendTrans(const char *subPk, const char *subDk, Qth_sendMode_e mode, quint8_t *value, quint32_t valLen, quint16_t *pkgId, Qth_sendCb_f sendCb);

/**
** @brief : Reports the location data of the positioning feature of the sub-device.
** @param [in] subPk: ProductKey generated when a product is created on Developer Center.
** @param [in] subDk: Unique identifier of the sub-device.
** @param [in] ttlvHead: location ttlv head
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_subDevLocReport(const char *subPk, const char *subDk, const char *location, quint16_t *pkgId, Qth_sendCb_f sendCb);

/**
** @brief: recv sub dev auth response
** @param [in] link: data source
** @param [in] chlAttr: data chlAttr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_subDevAuthResp(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv sub dev login response
** @param [in] link: data source
** @param [in] chlAttr: data chlAttr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_subDevLoginResp(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv sub dev logout response
** @param [in] link: data source
** @param [in] chlAttr: data chlAttr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_subDevLogoutResp(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv sub dev unauth response
** @param [in] link: data source
** @param [in] chlAttr: data chlAttr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_subDevUnauthResp(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv sub dev offline notify
** @param [in] link: data source
** @param [in] chlAttr: data chlAttr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_subDevOfflineNotify(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

#endif /* CONFIG_CLOUD_ENABLE_GATEWAY */

#ifdef __cplusplus
}
#endif

#endif /* __QTH_SUBDEV_H__ */
