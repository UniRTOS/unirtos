#ifndef __QTH_TIMEALIGNED_H__
#define __QTH_TIMEALIGNED_H__

#include "qth_link.h"
#include "qth_sdk_config.h"
#define QTH_BLE_TIMEZONE_SIZE 6

typedef struct
{
    Quos_tm_t tm;                             /* local time */
    char timezone[QTH_BLE_TIMEZONE_SIZE + 1]; /* timezone, such as "+08:00" */
    quint64_t timestamp;                      /* unix timestamp, no timezone, no summer time */
} Qth_bleTimeInfo_t;

typedef void (*Qth_bleTimeCb_f)(quint16_t pkgId, Qth_bleTimeInfo_t *bleTimeInfo);

/**
** @brief: recv time aligned rsp
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_cmdRecvTimeAlignedRsp(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv time aligned notify
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_cmdRecvTimeAlignedNotify(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: send time aligned request
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_timeAlignedReq(void);

/**
** @brief: ble time aligned init
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_timeAlignedInit(void);

/**
** @brief: set ble time reslut callback
** @param [in] callback: recv ntp data callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_timeAlignedSetResultCb(Qth_bleTimeCb_f callback);
#endif