/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.03.07
** @brief : the implements of DMP config
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_CONFIG_H__
#define __QTH_CONFIG_H__

#include "qth_ota.h"
#include "qhal_types.h"
#include "quos_tools.h"
#include "qhal_sdk_config.h"
#ifdef __cplusplus
extern "C"
{
#endif

#define QTH_PK_MAXSIZE (32)
#define QTH_PS_MAXSIZE (32)
#define QTH_DK_MINSIZE (4)
#define QTH_DK_MAXSIZE (32)
#define QTH_DS_MAXSIZE (32)
#define QTH_DK_USER_MAXSIZE (16)
#define QTH_BINDINGSECRET_SIZE (16)
#define QTH_BINDINGCODE_SIZE (16)
#define QTH_BINDINGKEY_SIZE (16)
#define QTH_M2M_CLIENTID_MAXSIZE (2 + QTH_PK_MAXSIZE + QTH_DK_MAXSIZE)
#define QTH_COMPNO_MAXSIZE (32)
#define QTH_COMPVER_MAXSIZE (64)
#define QTH_WIFI_SSID_MAXSIZE (32)
#define QTH_WIFI_PWD_MAXSIZE (64)
#define QTH_PSK_ID_MAXSIZE (32)
#define QTH_PSK_SECRET_MAXSIZE (32)

#define QTH_DEV_INFO_SDK_VER "2.3.1"
#define QTH_DEV_INFO_DATA_PROTOCOL_VER "1.8.0"
#define QTH_DEV_INFO_CMD_PROTOCOL_VER "3.0.0"
#define QTH_DEFAULT_LIFETIME 120
#define QTH_DEFAULT_SERVERURL_TLS "mqtts://iot-south.quectelcn.com:8886"
#define QTH_DEFAULT_SERVERURL "mqtt://iot-south.quectelcn.com:1883"
#define QTH_DEFAULT_SERVERIP "106.14.246.239"
#define QTH_DEFAULT_WIFI_NETCFG_ENABLE TRUE
#define QTH_DEFAULT_WIFI_NETCFG_TIMEOUT 300
#define QTH_BLE_MAX_CUST_ADV_DATA_LEN (2)
#ifndef CONFIG_CLOUD_BLE_MAX_CUSTOM
#define QTH_BLE_MAX_CUSTOM 5
#else
#define QTH_BLE_MAX_CUSTOM CONFIG_CLOUD_BLE_MAX_CUSTOM
#endif

enum
{
    QTH_WIFI_CONFIG_ENTER = 0, /* enter wifi configuration mode */
    QTH_WIFI_CONFIG_RECV = 1,  /* recv wifi configuration info */
    QTH_WIFI_CONFIG_CONNECT = 2,  /* connected to the configuration router */
    QTH_WIFI_CONFIG_BIND = 3,  /* user completes the device binding */
};
enum
{
    QTH_BLE_CONNECT_EVENT = 0, /* connected to the ble */
    QTH_BLE_DISCONNECT_EVENT = 1,  /* disconnected to the ble */
    QTH_BLE_BINDING_EVENT = 2,
    QTH_BLE_LOGIN_EVENT = 3,
    QTH_BLE_TX_DONE = 4,
    QTH_BLE_BINDING_DMP_EVENT = 5, /* The user successfully bound the device through DMP, which is only applicable when the external network is available */
};
typedef enum
{
    QTH_DEV_EVENT_WIFI_CONFIG = 0,   /* Device configur router events */
    QTH_DEV_EVENT_WIFI_CONNECT = 1,  /* Device connects router events */
    QTH_DEV_EVENT_DMP_CONNECT = 2, /* Device connects DMP events */
    QTH_DEV_EVENT_RESET = 3,         /* Device reset events */
    QTH_DEV_EVENT_REMOVE = 4,        /* Device remove events */
    QTH_DEV_EVENT_SLIENT = 5,        /* Device enter slient */
    QTH_DEV_EVENT_BLE = 6,    /* Device ble connection */
    QTH_DEV_EVENT_WAN_CONNECT = 7       , /* Device connects router events */
    QTH_DEV_EVENT_CONNECT_NOTIFY = 8,  
} Qth_devEvent_e;

/**
** @brief: dev event notification
** @param [in] event: dev event type
** @param [in] oprt_ret: Result equals 0 indicates successful upgrade, and non-zero returns the corresponding error code.
** @return: None
** @note: None
**/
typedef void (*Qth_devEventCb_f)(Qth_devEvent_e event, oprt_ret result);

/**
** @brief: ttlv data recv notification
** @param [in] ttlvHead: ttlv request data
** @return: ttlv response data
** @note: None
**/
typedef void (*Qth_ttlvRecvCb_f)(void *ttlvHead);

/**
** @brief: ttlv data read notification
** @param [in] id: ttlv id list
** @param [in] idNum: ttlv id num
** @return: ttlv response data
** @note: None
**/
typedef void *(*Qth_ttlvReqCb_f)(quint16_t id[], quint32_t idNum);
/**
** @brief: ttlv data read notification
** @param [in] id: ttlv id list
** @param [in] idNum: ttlv id num
** @return: ttlv response data
** @note: None
**/
typedef void *(*Qth_ttlvReqCb2_f)(quint16_t id[], quint32_t idNum, quint16_t pkgId);
/**
 * @brief ttlv server data recv notification
 * @param [in] ttlvHead: ttlv request data
 * @param [in] pkgId: package Id
 * @return: ttlv response data, if return null means no response
 */
typedef void *(*Qth_ttlvRecvServerCb_f)(void *ttlvHead, quint16_t pkgId);
/**
** @brief: trans data recv notification
** @param [in] pkgId: package Id
** @param [in] value: trans data value
** @param [in] valLen: trans data len
** @return: None
** @note: None
**/
typedef void (*Qth_transRecvCb_f)(quint8_t *value, quint32_t valLen);

typedef struct
{
    Qth_devEventCb_f devEventCb;
    Qth_ttlvRecvCb_f ttlvRecvCb;
    Qth_ttlvReqCb_f ttlvReqCb;
    Qth_ttlvReqCb2_f ttlvReqCb2;
    Qth_ttlvRecvServerCb_f ttlvRecvServerCb;
    Qth_transRecvCb_f transRecvCb;
    Qth_otaEventCb_t otaEventCb;
} Qth_eventCb_t;

typedef struct
{
    char identity[QTH_COMPNO_MAXSIZE]; /* MCU component identity */
    char version[QTH_COMPVER_MAXSIZE];  /* MCU component version */
} Qth_mcuInfo_t;

typedef enum
{
    QTH_AUTHTYPE_OTOS = 0, /* 一型一密 */
    QTH_AUTHTYPE_ODOS = 1, /* 一机一密 */
    QTH_AUTHTYPE_ODOC = 2, /* 一机一证 */
} Qth_authType_e;

/**
** @brief: init config，read config data from flash
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: this API should call first before any other config functions
**/
oprt_ret Qth_configInit(void);

/**
** @brief: set default config
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetDefault(void);

/**
** @brief: clear all config
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configClear(void);

/**
** @brief: get dev auth type
** @param [out] type: auth type
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: this config set by calling Qth_configSetDeviceInfo() or Qth_configSetODOSInfo()
**/
oprt_ret Qth_configGetAuthType(Qth_authType_e *type);

/**
** @brief : set pk ps info
** @param [in] pk: product key
** @param [in] ps: product secret
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetProductInfo(const char *pk, const char *ps);

/**
** @brief : get pk ps info
** @param [out] pk: product key
** @param [out] ps: product secret
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configGetProductInfo(char *pk, char *ps);

/**
** @brief : set dk ds info
** @param [in] dk: device key
** @param [in] ds: device secret
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: just used for OTOS type
**/
oprt_ret Qth_configSetDeviceInfo(const char *dk, const char *ds);

/**
** @brief : get dk ds info
** @param [out] dk: product key
** @param [out] ds: product secret
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configGetDeviceInfo(char *dk, char *ds);

/**
** @brief : set pk ps dk ds info
** @param [in] pk: product key
** @param [in] ps: product secret
** @param [in] dk: device key
** @param [in] ds: device secret
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: just used for ODOS type
**/
oprt_ret Qth_configSetODOSInfo(const char *pk, const char *ps, const char *dk, const char *ds);

/**
** @brief : set server url info
** @param [in] url: server url
** @param [in] ip: server ip
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetServer(const char *url, const char *ip);

/**
** @brief : get server url info
** @param [out] url: server url
** @param [out] ip: server ip
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configGetServer(char *url, char *ip);

/**
** @brief : set lifetime info
** @param [in] lifetime: lifetime for mqtt
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetLifetime(quint32_t lifetime);

/**
** @brief : get lifetime info
** @param [out] lifetime: lifetime for mqtt
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configGetLifetime(quint32_t *lifetime);

/**
** @brief : set user event callback
** @param [in] cb: callback
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetEventCb(Qth_eventCb_t cb);

/**
** @brief : get user event callback
** @param [out] cb: callback
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configGetEventCb(Qth_eventCb_t *cb);

/**
** @brief : set binding info
** @param [in] secret: binding secret
** @param [in] code: binding code
** @param [in] key: binding key
** @param [in] external: is it generated internally or set externally
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetBindingInfo(char *secret, char *code, quint8_t *key);

/**
** @brief : get binding info
** @param [out] secret: binding secret
** @param [out] code: binding code
** @param [out] key: binding key
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configGetBindingInfo(char *secret, char *code, quint8_t *key);

/**
** @brief : set binding info source
** @param [in] external: is it generated internally or set externally
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetBindingInfoSource(qbool external);

/**
** @brief : set binding flag
** @param [in] bindingFlag: if dev is binded
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetBindingFlag(qbool bindingFlag);

/**
** @brief : get binding flag
** @param [out] bindingFlag: if dev is binded
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configGetBindingFlag(qbool *bindingFlag);

/**
** @brief : set reset flag
** @param [in] resetFlag: reset flag
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetResetFlag(qbool resetFlag);

/**
** @brief : get reset flag
** @param [out] resetFlag: reset flag
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configGetResetFlag(qbool *resetFlag);

/**
** @brief : set module ver
** @param [in] version: version
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_configSetModuleVer(char *version);

/**
** @brief : get module ver
** @param [out] version: version
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_configGetModuleVer(char **version);

/**
** @brief : get module default ver
** @param [out] version: version
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_configGetModuleDefaultVer(char **version);

/**
** @brief : get mcu ver
** @param [in] mcuList: MCU list
** @param [in] count: MCU count
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_configSetMcuVer(Qth_mcuInfo_t *mcuList, quint16_t count);

/**
** @brief : set mcu ver
** @param [out] mcuList: MCU list
** @param [out] count: MCU count
** @param [out] mcuVer: MCU version
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_configGetMcuVer(Qth_mcuInfo_t **mcuList, quint16_t *count, char **mcuVer);

/**
** @brief : set ota info
** @param [in] identity: component identity
** @param [in] version: component version
** @param [in] type: component type
** @param [in] status: ota task status
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_configSetOtaInfo(char *identity, char *version, quint8_t *type, quint8_t *status);

/**
** @brief : get ota info
** @param [out] identity: component identity
** @param [out] version: component version
** @param [out] type: component type
** @param [out] status: ota task status
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_configGetOtaInfo(char *identity, char *version, quint8_t *type, quint8_t *status);

/**
** @brief : set wifi info
** @param [in] ssid: wifi ssid
** @param [in] pwd: wifi pwd
** @param [in] mcc: Mobile Network Code
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetWifiInfo(const char *ssid, const char *pwd, quint16_t mcc);

/**
** @brief : get wifi info
** @param [out] ssid: wifi ssid
** @param [out] pwd: wifi pwd
** @param [out] mcc: Mobile Network Code
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configGetWifiInfo(char *ssid, char *pwd, quint16_t *mcc);

/**
** @brief : clear wifi info
** @param : none
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configClearWifiInfo(void);

/**
** @brief : set wifi netcfg mode info
** @param [in] enable: if start netcfg if no wifi info saved
** @param [in] timeout: netcfg timeout, 180-600 or 0xffff(perpetual), uint: s
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: When the timeout value is set to 0xffff (65535), the device will remain in the configurable mode until the network configuration is successful.
**/
oprt_ret Qth_configSetNetcfgMode(qbool enable, quint16_t timeout);

/**
** @brief : get wifi netcfg mode info
** @param [out] enable: if start netcfg if no wifi info saved
** @param [out] timeout: netcfg timeout, 180-600 or 0xffff(perpetual), uint: s
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configGetNetcfgMode(qbool *enable, quint16_t *timeout);

/**
** @brief : set psk info
** @param [in] id: psk id
** @param [in] secret: psk secret
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetPskInfo(const char *id, const char *secret);

/**
** @brief : get psk info
** @param [out] id: psk id
** @param [out] secret: psk secret
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configGetPskInfo(char *id, char *secret);

/**
** @brief : get module mac
** @param [out] mac: mac
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note : none
**/
oprt_ret Qth_configGetModuleMac(char *mac);

/**
** @brief : set ble name
** @param [in] name: ble name
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetBleName(const char *name);

/**
** @brief : get ble name
** @param [out] name: ble name
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configGetBleName(char *name);

/**
** @brief : print system config info
** @param [in]: none
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configPrintCfgInfo(void);

/**
** @brief : product info temp
** @param [out]  productInfo:product info
** @param [in]  direct: TRUE: copy currently product info to productInfo;FALSE: copy productInfo to currently product info.
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configProductInfoReplace(void *productInfo,qbool direct);

/**
** @brief : get hex band product index
** @return : hex band product index
** @note: This api is valid only in the mcu firmware
**/
quint8_t Qth_configHexBuandProdIndexGet(void);

/**
** @brief : set hex band product index
** @param [in] index: hex band product index
** @return : none
** @note: This api is valid only in the mcu firmware
**/
void Qth_configHexBuandProdIndexSet(quint8_t index);

/**
** @brief : add new ble bindcode
** @param [in] bindcode: bindcode string 
** @return : >=0 is bindcode sortId , Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configAddBleBindcode(char *bindcode);

/**
** @brief : get ble bindcode
** @param [in] sortId: bindcode sortId
** @return :  bindcode string of  sortId
** @note: none
**/
char *Qth_configGetBleBindcode(int sortId);

/**
** @brief : delete ble bindcode
** @param [in] sortId: bindcode sortId
** @return :  OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configDelBleBindcode(quint8_t sortId);

/**
** @brief : check bindcode buff is empty or not
** @return : TRUE is empty, FALSE is not
** @note: none
**/
qbool Qth_configBindCodeIsEmpty(void);

/**
** @brief : check bindcode buff is full or not
** @return : TRUE is full, FALSE is not
** @note: none
**/
qbool Qth_configBindCodeIsFull(void);

/**
** @brief : clear all bindcode
** @return : none
** @note: none
**/
void Qth_configClearAllBindCode(void);

/**
** @brief : get old binding secret
** @param [in] encryptedSecret: encrypted old binding secret
** @return : secretLen: old binding secret length
** @note: none
**/
quint8_t Qth_configGetoldBindingSecret(char *encryptedSecret);

/**
** @brief : set old binding secret
** @param [in] oldSecret: old binding secret
** @param [in] secretLen: old binding secret length
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_configSetoldBindingSecret(char *oldSecret,quint32_t secretLen);


/**
 * @brief : set custom adv data 
 * @param [in] custAdvData:  custom adv data
 * @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
 * @note: max length is QTH_BLE_MAX_CUST_ADV_DATA_LEN
 */
oprt_ret Qth_configSetCustBleAdvData(quint8_t *custAdvData);

/**
 * @brief : set custom adv data 
 * @param [in] custAdvData:  custom adv data
 * @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
 * @note: max length is QTH_BLE_MAX_CUST_ADV_DATA_LEN
 */
oprt_ret Qth_configGetCustBleAdvData(quint8_t *custAdvData);

#ifndef CONFIG_CLOUD_LQTH_DMP
#define LQTH_DMP LL_DBG
#else   
#define LQTH_DMP CONFIG_CLOUD_LQTH_DMP
#endif

#ifndef CONFIG_CLOUD_LQTH_CMD
#define LQTH_CMD LL_DBG
#else
#define LQTH_CMD CONFIG_CLOUD_LQTH_CMD
#endif

#ifndef CONFIG_CLOUD_LQTH_CONFIG
#define LQTH_CONFIG LL_DBG
#else
#define LQTH_CONFIG CONFIG_CLOUD_LQTH_CONFIG
#endif

#ifndef CONFIG_CLOUD_LQTH_DEV
#define LQTH_DEV LL_DBG
#else
#define LQTH_DEV CONFIG_CLOUD_LQTH_DEV
#endif

#ifndef CONFIG_CLOUD_LQTH_LAN
#define LQTH_LAN LL_DBG
#else
#define LQTH_LAN CONFIG_CLOUD_LQTH_LAN
#endif

#ifndef CONFIG_CLOUD_LQTH_LINK
#define LQTH_LINK LL_DBG
#else
#define LQTH_LINK CONFIG_CLOUD_LQTH_LINK
#endif

#ifndef CONFIG_CLOUD_LQTH_LOC
#define LQTH_LOC LL_DBG
#else
#define LQTH_LOC CONFIG_CLOUD_LQTH_LOC
#endif

#ifndef CONFIG_CLOUD_LQTH_NTP
#define LQTH_NTP LL_DBG
#else
#define LQTH_NTP CONFIG_CLOUD_LQTH_NTP
#endif

#ifndef CONFIG_CLOUD_LQTH_OTA
#define LQTH_OTA LL_DBG
#else
#define LQTH_OTA CONFIG_CLOUD_LQTH_OTA
#endif

#ifndef CONFIG_CLOUD_LQTH_WAN
#define LQTH_WAN LL_DBG
#else
#define LQTH_WAN CONFIG_CLOUD_LQTH_WAN
#endif

#ifndef CONFIG_CLOUD_LQTH_WIFI
#define LQTH_WIFI LL_DBG
#else
#define LQTH_WIFI CONFIG_CLOUD_LQTH_WIFI
#endif

#ifndef CONFIG_CLOUD_LQTH_CFGSET
#define LQTH_CFGSET LL_DBG
#else
#define LQTH_CFGSET CONFIG_CLOUD_LQTH_CFGSET
#endif

#ifndef CONFIG_CLOUD_LQTH_SECURE
#define LQTH_SECURE LL_DBG
#else
#define LQTH_SECURE CONFIG_CLOUD_LQTH_SECURE
#endif

#ifndef CONFIG_CLOUD_LQTH_SUBDEV
#define LQTH_SUBDEV LL_DBG
#else
#define LQTH_SUBDEV CONFIG_CLOUD_LQTH_SUBDEV
#endif

#ifndef CONFIG_CLOUD_LQTH_SUBMGR
#define LQTH_SUBMGR LL_DBG
#else
#define LQTH_SUBMGR CONFIG_CLOUD_LQTH_SUBMGR
#endif

#ifndef CONFIG_CLOUD_LQTH_SUBOTA
#define LQTH_SUBOTA LL_DBG
#else
#define LQTH_SUBOTA CONFIG_CLOUD_LQTH_SUBOTA
#endif

#ifndef CONFIG_CLOUD_LQTH_MBSUB
#define LQTH_MBSUB LL_DBG
#else
#define LQTH_MBSUB CONFIG_CLOUD_LQTH_MBSUB
#endif

#ifndef CONFIG_CLOUD_LQTH_MBFILE
#define LQTH_MBFILE LL_DBG
#else
#define LQTH_MBFILE CONFIG_CLOUD_LQTH_MBFILE
#endif

#ifndef CONFIG_CLOUD_LQTH_MBDEV
#define LQTH_MBDEV LL_DBG
#else
#define LQTH_MBDEV CONFIG_CLOUD_LQTH_MBDEV
#endif

#ifndef CONFIG_CLOUD_LQTH_MBDOWN
#define LQTH_MBDOWN LL_DBG
#else
#define LQTH_MBDOWN CONFIG_CLOUD_LQTH_MBDOWN
#endif

#ifndef CONFIG_CLOUD_LQTH_MBOTA
#define LQTH_MBOTA LL_DBG
#else
#define LQTH_MBOTA CONFIG_CLOUD_LQTH_MBOTA
#endif

#ifndef CONFIG_CLOUD_LQTH_MBOTAD
#define LQTH_MBOTAD LL_DBG
#else
#define LQTH_MBOTAD CONFIG_CLOUD_LQTH_MBOTAD
#endif

#ifndef CONFIG_CLOUD_LQTH_MBOTAP
#define LQTH_MBOTAP LL_DBG
#else
#define LQTH_MBOTAP CONFIG_CLOUD_LQTH_MBOTAP
#endif

#ifndef CONFIG_CLOUD_LQTH_BLE
#define LQTH_BLE LL_DBG
#else
#define LQTH_BLE CONFIG_CLOUD_LQTH_BLE
#endif

#ifndef CONFIG_CLOUD_LQTH_BIND
#define LQTH_BIND LL_DBG
#else
#define LQTH_BIND CONFIG_CLOUD_LQTH_BIND
#endif

#ifndef CONFIG_CLOUD_LQTH_BLE_TIME
#define LQTH_BLE_TIME LL_DBG
#else
#define LQTH_BLE_TIME CONFIG_CLOUD_LQTH_BLE_TIME
#endif


#ifdef __cplusplus
}
#endif

#endif /* __QTH_CONFIG_H__ */
