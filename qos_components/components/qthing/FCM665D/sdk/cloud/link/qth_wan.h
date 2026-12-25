/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.03.07
** @brief : the implements of wan data transmission
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_WAN_H__
#define __QTH_WAN_H__

#include "qth_link.h"
#include "quos_socket.h"
#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

/**
** @brief: wan init
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_wanInit(void);

/**
** @brief: wan link recv data callback
** @param [in] endPoint: received endPoint, for wan is mqtt topic
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: void
** @note: none
**/
void Qth_wanRecvData(char *endPoint, quint16_t pkgId, quint8_t *payload, quint32_t payloadLen);

/**
** @brief: wan link recv event callback
** @param [in] chlFd: pointer of socket fd
** @param [in] event: link event
** @return: void
** @note: none
**/
void Qth_wanRecvEvent(void *chlFd, oprt_ret event);

/**
** @brief: wan error handle
** @param [in] errCode: error code
** @return: void
** @note: none
**/
void Qth_wanErrHandle(oprt_ret errCode);

/**
** @brief: wan link send data
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] mode: mode
** @param [in] payload: data
** @param [in] payloadLen: data len
** @param [in] cb: callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_wanSendData(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, Qth_sendMode_e mode, quint8_t *payload, quint32_t payloadLen, Quos_socketSendNodeCb_f sendCb, Quos_socketRecvNodeCb_f recvCb, qbool isAck);

/**
** @brief: recv write dev exception command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
void Qth_wanRecvWriteExcept(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv write dev config command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_wanRecvWriteDevCfg(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv write dev manage command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_wanRecvWriteDevManage(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv read dev info command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_wanRecvReadDevInfo(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv read dev status command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_wanRecvReadDevStatus(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: report dev info to DMP
** @param [in] ids: dev status id array
** @param [in] size: dev status id count
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: When size is 0, report all available ID data
**/
oprt_ret Qth_wanSendDevInfo(quint16_t ids[], quint32_t size);

/**
** @brief: report dev status to DMP
** @param [in] ids: dev status id array
** @param [in] size: dev status id count
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: When size is 0, report all available ID data
**/
oprt_ret Qth_wanSendDevStatus(quint16_t ids[], quint32_t size);

/**
** @brief: get dev info
** @param [in] ids: dev status id array
** @param [in] size: dev status id count
** @return: ttlv head
** @note: When size is 0, return all available ID data
**/
void *Qth_wanGetDevInfo(quint16_t ids[], quint32_t size);

/**
** @brief: get dev status
** @param [in] ids: dev status id array
** @param [in] size: dev status id count
** @return: ttlv head 
** @note: When size is 0, return all available ID data
**/
void *Qth_wanGetDevStatus(quint16_t ids[], quint32_t size);

/**
** @brief: stop wan reconnect
** @param [in]: none
** @return: none
** @note: Invoke this API to stop the WAN reconnection timer and clear relevant information.
**/
void Qth_wanStopReconnect(void);

/**
** @brief: DMP error codes are converted to local error codes
** @param [in] dmpCode: DMP error code
** @return: none
** @note: none
**/
oprt_ret Qth_wanErrcodeConversion(quint16_t dmpCode);

#ifdef __cplusplus
}
#endif

#endif /* __QTH_WAN_H__ */
