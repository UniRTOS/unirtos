/*************************************************************************
** @author : larry.chen
** @version : 0.0.1
** @date : 2023.03.28
** @brief : the implements of wifi processing
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_WIFI_H__
#define __QTH_WIFI_H__

#include "qth_config.h"
#include "qhal_types.h"
#include "qth_network.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef enum
{
    QTH_WIFI_CFGMODE_SLIENT = 0,   /* Distribution network after the timeout in silent mode */
    QTH_WIFI_CFGMODE_BACKROUTE = 1, /* Distribution network timeout after connected backup routing */
}Qth_wifiConfigMode_e;

typedef enum
{
    QTH_WIFI_CFGSTA_NOT_CONFIG = 0, /* Not configured network */
    QTH_WIFI_CFGSTA_CONFIGING,     /* In network configuration */
    QTH_WIFI_CFGSTA_ALREADY_CONFIG, /* Network has been configured */
    QTH_WIFI_CFGSTA_CONNECTING, /* In network connecting  */
    QTH_WIFI_CFGSTA_BINDING, /* In network binding  */
} Qth_wifiConfigStatus_e;

/**
** @brief: wifi init
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_wifiInit(void);

/**
** @brief: open wifi netcfg
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_wifiOpenNetcfg(Qth_wifiConfigMode_e mode);

/*
** @brief:close wifi netcfg and disconnect route
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
*/
oprt_ret Qth_wifiCloseNetcfg(void);

/*
** @brief:close wifi netcfg
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
*/
oprt_ret Qth_wifiCloseNetcfg_ex(void);

/**
** @brief: connect route
** @param [in] ssid: ssid
** @param [in] pwd: pwd
** @param [in] mcc: Mobile Network Code, If the value is 0, the default is China
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_wifiConnect(char *ssid, char *pwd, quint16_t mcc);

#if (1 == CONFIG_CLOUD_ENABLE_WIFI_SWITCH)
/**
** @brief : set wifi switching state
** @param [in] state: state
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_wifiSetWifiSwitchSta(qbool state);

/**
** @brief : get wifi switching state
** @param [out] state: state
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_wifiGetWifiSwitchSta(qbool *state);

/**
** @brief: recv wifi scan list command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_wifiRecvScanListReq(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv wifi switch command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_wifiRecvSwitchNotify(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief : get wifi rssi
** @param [out] rssi: rssi
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_wifiRssiGet(qint8_t *rssi);

#endif

/**
** @brief: start wifi connect
** @param: none
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: If there is currently saved router information, the connection will be automatically initiated
**/
oprt_ret Qth_wifiStartConnect(void);

/**
** @brief: stop wifi connect
** @param: none
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/

oprt_ret Qth_wifiStopConnect(void);


/**
** @brief: set wifi network config status
** @param: status for :QTH_WIFI_CONFIG_ENTER ,QTH_WIFI_CONFIG_RECV, QTH_WIFI_CONFIG_CONNECT, QTH_WIFI_CONFIG_BIND
** @return:none
** @note: none
**/
void Qth_wifiSetCfgStatus(qint32_t  status);

/**
** @brief: get wifi network config status
** @param: none
** @return: wifi config status
** @note: none
**/
Qth_wifiConfigStatus_e Qth_wifiGetCfgStatus(void);

/**
** @brief: get wifi network connect status
** @param: none
** @return: wifi connect status
** @note: none
**/
qbool Qth_wifiGetConnState(void);

/**
** @brief: Clear wifi info cached
** @param: none
** @return: none
** @note: none
**/
void Qth_wifiCacheClear(void);

#ifdef __cplusplus
}
#endif

#endif
