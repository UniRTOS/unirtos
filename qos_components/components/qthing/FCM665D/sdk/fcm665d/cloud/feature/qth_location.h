/*************************************************************************
** @author: larry.chen
** @version: 0.0.1
** @date: 2023.03.22
** @brief: the implements of location
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_LOCATION_H__
#define __QTH_LOCATION_H__

#include "qth_link.h"
#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

/**
** @brief: get inside supported location types
** @param [in] : none
** @return: supported location types
** @note: none
**/
char *Qth_locGetSupportType(void);

/**
** @brief: get inside supported location types
** @param [in] : none
** @return: TTLV data table, node is the supported positioning type
** @note: Call Quos_ttlvFree() to release the resource after getting the information
**/
void *Qth_locGetSupportType_ex(void);

/**
** @brief: get inside location data
** @param [in]: none
** @return: NMEA-0183 format, such as $WIFI,687724457D14,515545435F574946495F544553542C,-100*2A, max 6 wifi location info
** @note: Call Quos_ttlvFree() to release the resource after getting the information
**/
void *Qth_locGetInsideLocation(void);

/**
** @brief: get inside location data
** @param [in] titleTtlv: TTLV data table head of positioning type to be reported
** @return: NMEA-0183 format, such as $WIFI,687724457D14,515545435F574946495F544553542C,-100*2A, max 6 wifi location info
** @note: Call Quos_ttlvFree() to release the resource after getting the information
**/
void *Qth_locGetInsideLocation_ex(const void *titleTtlv);

/**
** @brief: send inside location data
** @param [out] pkgId: send package id, returns the currently sent message Id so that the final sent result can be compared in the callback function
** @param [in] sendCb: send callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: just support wifi location
**/
oprt_ret Qth_locSendInsideLocation(quint16_t *pkgId, Qth_sendCb_f sendCb);

/**
** @brief: send inside location data
** @param [in] titleTtlv: TTLV data table head of positioning type to be reported
** @param [out] pkgId: send package id, returns the currently sent message Id so that the final sent result can be compared in the callback function
** @param [in] sendCb: send callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: just support wifi location
**/
oprt_ret Qth_locSendInsideLocation_ex(const void *titleTtlv, quint16_t *pkgId, Qth_sendCb_f sendCb);

/**
** @brief: send outside location data
** @param [in] location: NMEA-0183 format, such as "$GNGGA,022106.000,3034.6466,N,10403.5680,E,1,7,1.04,470.2,M,-31.9,M,,*6B"
** @param [out] pkgId: send package id, returns the currently sent message Id so that the final sent result can be compared in the callback function
** @param [in] sendCb: send callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_locSendOutsideLocation(char *location, quint16_t *pkgId, Qth_sendCb_f sendCb);

/**
** @brief: send inside location data
** @param [in] nmeaTtlv: TTLV data table head of NMEA sentence data to be reported
** @param [out] pkgId: send package id, returns the currently sent message Id so that the final sent result can be compared in the callback function
** @param [in] sendCb: send callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: just support wifi location
**/
oprt_ret Qth_locSendOutsideLocation_ex(const void *nmeaTtlv, quint16_t *pkgId, Qth_sendCb_f sendCb);

/**
** @brief: recv read dev location info command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_locRecvReadLocation(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

#ifdef __cplusplus
}
#endif

#endif
