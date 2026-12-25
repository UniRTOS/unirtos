/*************************************************************************
** @author : larry.chen
** @version : 0.0.1
** @date : 2023.03.23
** @brief : the implements of ntp process
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_NTP_H__
#define __QTH_NTP_H__

#include "qth_link.h"
#include "quos_time.h"
#include "qhal_types.h"

#define QTH_NTP_TIMEZONE_SIZE 6

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct
{
    Quos_tm_t tm;                             /* local time */
    char timezone[QTH_NTP_TIMEZONE_SIZE + 1]; /* timezone, such as "+08:00" */
    quint64_t timestamp;                      /* unix timestamp, no timezone, no summer time */
} Qth_ntpInfo_t;

typedef void (*Qth_ntpCb_f)(quint16_t pkgId, Qth_ntpInfo_t *ntpInfo);

/**
** @brief: set ntp result callback
** @param [in] callback: recv ntp data callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_ntpSetResultCb(Qth_ntpCb_f callback);

/**
** @brief: send ntp request
** @param [out] pkgId: send package id, returns the currently sent message Id so that the final sent result can be compared in the callback function
** @param [in] sendCb: send callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_ntpSendNtpReq(quint16_t *pkgId, Qth_sendCb_f sendCb);

/**
** @brief: send ntp request with extended functionality.
** @param [out] pkgId: send package id, returns the currently sent message Id so that the final sent result can be compared in the callback function
** @param [in] timezoneId A pointer to a string representing the desired time zone identifier. This is used to adjust the NTP response according to the specified time zone.
** @param [in] sendCb: send callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_ntpSendNtpReq_Ex(quint16_t *pkgId,const char *timezoneId, Qth_sendCb_f sendCb);
/**
** @brief: recv get ntp response command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_ntpRecvNtpResp(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: update ntp timezone
** @param [in] zoneString: timezone string, such as "+08:00"
** @return: none
** @note: none
**/
void Qth_ntpUpdateTimeZone(char *zoneString);

#ifdef __cplusplus
}
#endif

#endif /* __QTH_NTP_H__ */
