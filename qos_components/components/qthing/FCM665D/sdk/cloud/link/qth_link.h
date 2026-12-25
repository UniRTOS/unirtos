/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.03.07
** @brief : the implements of lan data link
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_LINK_H__
#define __QTH_LINK_H__

#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef enum
{
    QTH_LINK_TYPE_WAN = (1 << 0),
    QTH_LINK_TYPE_LAN_TCP = (1 << 1),
    QTH_LINK_TYPE_LAN_UDP = (1 << 2),
    QTH_LINK_TYPE_BLE = (1 << 3),
    QTH_LINK_TYPE_MAX = (1 << 4),
} Qth_linkType_e;

typedef enum
{
    QTH_APP_TYPE_GATEWAY = (1 << 0),
    QTH_APP_TYPE_SUBDEV = (1 << 1),
} Qth_appType_e;

typedef enum
{
    QTH_SEND_AT_MOST_ONCE = 0,  /* The message is sent only once, without acknowledgement or retransmission. It may be lost or duplicated */
    QTH_SEND_AT_LEAST_ONCE = 1, /* The message is sent at least once until an acknowledgement is received. It may be duplicated. */
    QTH_SEND_EXACTLY_ONCE = 2,  /* The message is sent only once and ensured to be received only once by the receiver. It will not be lost or duplicated. */
} Qth_sendMode_e;

/* 设备属性 */
typedef struct
{
    quint16_t pkgId;
    struct
    {
        quint16_t pkgId;
        quint16_t cmd;
    } old;
} Qth_linkDevAttr_t;

/* 通道属性 */
typedef struct
{
    Qth_linkType_e link;
    void *chlFd;
    void *param;
    quint16_t pkgId;
} Qth_linkChlAttr_t;

/**
** @brief: data send result notification
** @param [in] pkgId: package Id
** @param [in] result: TRUE on success. FALSE on error.
** @return: None
** @note: None
**/
typedef void (*Qth_sendCb_f)(quint16_t pkgId, qbool result);

/**
** @brief: link send result notification
** @param [in] devAttr: device attr
** @param [in] pkgId: package Id
** @param [in] result: TRUE on success. FALSE on error.
** @return: None
** @note: None
**/
typedef void (*Qth_linkSendCb_f)(Qth_linkDevAttr_t *devAttr, quint16_t pkgId, qbool result);

/**
** @brief: link init
** @param: None
** @return: None
** @note: None
**/
oprt_ret Qth_linkInit(void);

/**
** @brief: recv link data
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] payload: payload data
** @param [in] payloadLen: payload data len
** @return: none
** @note: none
**/
void Qth_linkRecvHandle(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint8_t *payload, quint32_t payloadLen);

/**
** @brief: add link channel
** @param [in] link: link type
** @param [in] chlFd: socket channel fd
** @param [in] param: socket channel param
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_linkAddChannel(Qth_linkType_e link, void *chlFd, void *param);

/**
** @brief: del link channel
** @param [in] link: link type
** @param [in] chlFd: socket channel fd
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_linkDelChannel(Qth_linkType_e link, void *chlFd);

/**
** @brief: get channel num for link
** @param [in] link: link type
** @return: active link channel num
** @note: none
**/
quint16_t Qth_linkGetChannelNum(Qth_linkType_e link);

/**
** @brief: get channel fd for link
** @param [in] link: link type
** @param [in] link: link param
** @return: channel handlen
** @note: none
**/
void *Qth_linkGetChannelFd(Qth_linkType_e link, void *param);

/**
** @brief: use pkgId to find the device attr
** @param [in] pkgId: pkgId
** @return: device attr
** @note: this API can only be called in sendCb to avoid causing exceptions
**/
Qth_linkDevAttr_t *Qth_linkGetDevAttrByPkgId(quint16_t pkgId);

/**
** @brief: send ttlv request
** @param [in] devAttr: gateway device use NULL, sub-device use device attributes.
** @param [in] mode: mode
** @param [in] cmd: cmd
** @param [in] ttlvHead: ttlvHead
** @param [in] sendCb: send result callback
** @return: >= 0 on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_linkSendTtlvReq(Qth_linkDevAttr_t *devAttr, Qth_linkType_e link, Qth_sendMode_e mode, quint16_t cmd, void *ttlvHead, Qth_sendCb_f sendCb);

/**
** @brief: send ttlv response
** @param [in] devAttr: gateway device use NULL, sub-device use device attributes.
** @param [in] mode: mode
** @param [in] cmd: cmd
** @param [in] pkgId: pkgId
** @param [in] ttlvHead: ttlvHead
** @return: >= 0 on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_linkSendTtlvResp(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, Qth_sendMode_e mode, quint16_t cmd, quint16_t pkgId, void *ttlvHead);

/**
** @brief: send trans request
** @param [in] devAttr: gateway device use NULL, sub-device use device attributes.
** @param [in] mode: mode
** @param [in] cmd: cmd
** @param [in] payload: payload
** @param [in] payloadLen: payloadLen len
** @param [in] sendCb: send result callback
** @return: >= 0 on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_linkSendTransReq(Qth_linkDevAttr_t *devAttr, Qth_linkType_e link, Qth_sendMode_e mode, quint16_t cmd, quint8_t *payload, quint32_t payloadLen, Qth_sendCb_f sendCb);


oprt_ret Qth_linksendConnNotifyReq(Qth_linkType_e link, quint16_t cmd, void *ttlvHead);

#ifdef __cplusplus
}
#endif

#endif /* __QTH_LINK_H__ */
