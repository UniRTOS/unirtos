/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.03.07
** @brief : the implements of lan data transmission
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_LAN_H__
#define __QTH_LAN_H__

#include "qth_link.h"
#include "quos_socket.h"
#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define QTH_LAN_DISCOVER_PORT 6606
#define QTH_LAN_CONTROL_PORT 6607

#define QTH_LAN_TIMEOUT (5 * SWT_ONE_SECOND)
#define QTH_LAN_CLIENT_TIMEOUT (30 * SWT_ONE_SECOND)
#define QTH_LAN_MAX_CLIENT 3
#define QTH_LAN_RANDOM_SIZE 16

enum
{
    QTH_DPID_LAN_PKDKLISTS = 1, /* PK DKlists */
    QTH_DPID_LAN_PROT_VER = 2,  /* UDP Discover Version */
    QTH_DPID_LAN_PK = 3,        /* PK */
    QTH_DPID_LAN_DK = 4,        /* DK */
    QTH_DPID_LAN_IP = 5,        /* Device IP */
    QTH_DPID_LAN_PORT = 6,      /* Device LAN COMM TCP Port */
    QTH_DPID_LAN_TCP_VER = 7,   /* Device LAN COMM TCP Protocol Version */
};

enum 
{
    QTH_DPID_LAN_RANDOM = 1,
    QTH_DPID_LAN_SIGN = 2,
    QTH_DPID_LAN_ERRCODE = 3,
};

enum
{
    QTH_DPID_LAN_RECV_PHYMODEL_ERRCODE = 1,
};

#define QTH_LAN_RECV_PHYMODEL_SUCCESS 0
#define QTH_LAN_RECV_PHYMODEL_FAILED -1

/**
** @brief : init lan components
** @param [in] : none
** @param [out] : none
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: this API should call first before any other lan functions
**/
oprt_ret Qth_lanInit(void);

/**
** @brief: lan link send tcp data
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] mode: mode
** @param [in] payload: data
** @param [in] payloadLen: data len
** @param [in] sendCb: send callback
** @param [in] recvCb: recv callback
** @param [in] isAck: Whether to answer data
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_lanSendTcpData(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, Qth_sendMode_e mode, quint8_t *payload, quint32_t payloadLen, Quos_socketSendNodeCb_f sendCb, Quos_socketRecvNodeCb_f recvCb, qbool isAck);

/**
** @brief: lan link send udp data
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] mode: mode
** @param [in] payload: data
** @param [in] payloadLen: data len
** @param [in] sendCb: send callback
** @param [in] recvCb: recv callback
** @param [in] isAck: Whether to answer data
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_lanSendUdpData(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, Qth_sendMode_e mode, quint8_t *payload, quint32_t payloadLen, Quos_socketSendNodeCb_f sendCb, Quos_socketRecvNodeCb_f recvCb, qbool isAck);

/**
** @brief: recv app dev discover callback
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: payload
** @param [in] payloadLen: payloadLen len
** @return: void
** @note: none
**/
void Qth_lanRecvDevDiscover(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv app random request callback
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: payload
** @param [in] payloadLen: payloadLen len
** @return: void
** @note: none
**/
void Qth_lanRecvRandomReq(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: encrypt ttlv payload
** @param [in] link: data source
** @param [in] endPoint: endPoint
** @param [in] srcData: src data
** @param [in] srcDataLen: src data len
** @param [out] encryptDataLen: encrypt data len
** @return: encrypt data
** @note: none
**/
quint8_t *Qth_lanEncryptTtlvPayload(Qth_linkChlAttr_t *chlAttr, quint8_t *srcData, quint32_t srcDataLen, quint32_t *encryptDataLen);

/**
** @brief: decrypt ttlv payload
** @param [in] link: data source
** @param [in] endPoint: endPoint
** @param [inout] srcData: src data
** @param [in] srcDataLen: src data len
** @return: decrypt data len
** @note: none
**/
quint32_t Qth_lanDecryptTtlvPayload(Qth_linkChlAttr_t *chlAttr, quint8_t *srcData, quint32_t srcDataLen);


/**
** @brief: ble disconnected process
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_lanBleDisconnected(void);

/**
** @brief: recv app login callback
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: payload
** @param [in] payloadLen: payloadLen len
** @return: void
** @note: none
**/
void Qth_lanRecvLoginReq(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv app heartbeat callback
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: payload
** @param [in] payloadLen: payloadLen len
** @return: void
** @note: none
**/
void Qth_lanRecvHeartbeat(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

#ifdef __cplusplus
}
#endif

#endif /* __QTH_LAN_H__ */
