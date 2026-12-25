/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.03.07
** @brief : the implements of DMP connect
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_DEV_H__
#define __QTH_DEV_H__

#include "qhal_types.h"
#include "qth_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef enum
{
    QTH_DEV_ACTION_AUTH = 0,
    QTH_DEV_ACTION_CONN,
    QTH_DEV_ACTION_RESET,
} Qth_devAction_e;

typedef enum
{
    QTH_DEV_STATUS_NETCFG = 0,             // netcfg status, ble adv started
    QTH_DEV_STATUS_NETCFGED = 2,           // netcfged status, get ssid/pwd success
    QTH_DEV_STATUS_CONNECTED_ROUTE = 3,    // route connected status, connect route success
    QTH_DEV_STATUS_CONNECTED_DMP = 4,    // DMP connected status, connect DMP success
    QTH_DEV_STATUS_SLIENT = 5,             // slient, ble adv not started
} Qth_devStatus_e;

typedef enum
{
    QTH_DEV_STATUS_BLE = 0,
    QTH_DEV_STATUS_WIFI = 1,
    QTH_DEV_STATUS_ETH = 2,
    QTH_DEV_STATUS_CELL = 3,
    QTH_DEV_STATUS_DMP = 4,
} Qth_devStatusType_e;

typedef struct
{
    quint8_t ble:1;
    quint8_t wifi:1;
    quint8_t eth:1;
    quint8_t cell:1;
    quint8_t dmp:1;
} Qth_devStatus_t;

typedef enum
{
    QTH_DEV_CONN_NOTIFY_AP_SCANN = 0x10,    //scanning for routers
    QTH_DEV_CONN_NOTIFY_ROUTE = 0x20,       //connecting to router
    QTH_DEV_CONN_NOTIFY_CLOUD_AUTH = 0x30,  //authenticating with cloud platform
    QTH_DEV_CONN_NOTIFY_CLOUD_LOGIN = 0x40, //logging into cloud platform
    QTH_DEV_CONN_NOTIFY_CLOUD_REST = 0x50,  //resetting cloud platform
    QTH_DEV_CONN_NOTIFY_CLOUD_BIND = 0x60,  //binding cloud platform
    QTH_DEV_CONN_NOTIFY_SUCCESS = 0xFFFE,   //connection successful
    QTH_DEV_CONN_NOTIFY_FAIL = 0xFFFF,      //connection failed
}Qth_devConnNotify_e;

typedef enum
{
    QTH_DEV_CONN_ERR_SCAN_NO_AP = 0x0001,   //unable to scan for specified router
    QTH_DEV_CONN_ERR_AP_UNKNOWN = 0x0101,   //wifi connection failed (unknown reason)
    QTH_DEV_CONN_ERR_BEACON_LOST = 0x0102,  //wifi connection BEACON lost
    QTH_DEV_CONN_ERR_PASSWORD = 0x0103,     //wifi connection password incorrect
    QTH_DEV_CONN_ERR_NO_AP = 0x0104,        //wifi connection AP not found
    QTH_DEV_CONN_ERR_AP_AUTH = 0x0105,      //wifi connection authentication failed
    QTH_DEV_CONN_ERR_DHCP_FAIL = 0x0106,    //wifi connection DHCP failed
    QTH_DEV_CONN_ERR_ASSOC_FULL = 0x0107,    //wifi connection ASSOC full
    QTH_DEV_CONN_ERR_ASSOC_FAIL = 0x0108,    //wifi connection ASSOC failed
    QTH_DEV_CONN_ERR_INTERNET_FAIL = 0x0109, //wifi connection internet failed
    QTH_DEV_CONN_ERR_TIMEOUT = 0x010A,      //wifi connection timeout
    QTH_DEV_CONN_ERR_CLOUD_GEN = 0x0201,    //general cloud connection error
    QTH_DEV_CONN_ERR_CLOUD_PARAM =0x0202,   //invalid parameters for cloud connection
    QTH_DEV_CONN_ERR_CLOUD_MEM = 0x0203,    //memory allocation failure for cloud connection         
    QTH_DEV_CONN_ERR_CLOUD_CFG = 0x0204,    //failed to get configuration for cloud connection
    QTH_DEV_CONN_ERR_CLOUD_AUTH = 0x0205,   //device not authenticated for cloud connection
    QTH_DEV_CONN_ERR_CLOUD_FAIL = 0x0206,   //device connection to cloud failed
    QTH_DEV_CONN_ERR_CLOUD_RESET = 0x0207,  //device reset for cloud connection failed
    QTH_DEV_CONN_ERR_CLOUD_REMOVE = 0x0208, //device removal from cloud connection failed
    QTH_DEV_CONN_ERR_CLOUD_DS = 0x0209,     //device reset exception (device received a new device key)
    QTH_DEV_CONN_ERR_BIND_INVALID = 0x0301, //binding platform returned binding_code invalid
    QTH_DEV_CONN_ERR_BIND_MEM = 0x0302,     //memory allocation failure causing binding_code report failure
    QTH_DEV_CONN_ERR_BIND_TIMEOUT = 0x0303, //binding_code report timeout and still not bound
    //QTH_DEV_CONN_ERR_MQTT = 0x4xxx,       //cloud platform connection error, 4xxx corresponds to QUOS_MQTT errorCode
}Qth_devConnErrCode_e;

/**
** @brief: dev connect init
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_devConnInit(void);

/**
** @brief: dev connect to DMP
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: after netcfg success, call this function to connect DMP platfrom
**/
oprt_ret Qth_devConnect(void);

/**
** @brief: dev disconnect from DMP
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_devDisconnect(void);

/**
** @brief: dev reset
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: clean wifi info, enter netcfg status again, after netcfg success, update new ds from DMP
**/
oprt_ret Qth_devReset(void);

/**
** @brief: dev remove from DMP
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: clean wifi and ds info, enter netcfg status again, after netcfg success, call Qth_devConnect() as new device
**/
oprt_ret Qth_devRemove(void);

/**
** @brief: get dev status
** @param [out] status: dev status
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_devGetStatus(Qth_devStatus_e *status);

/**
** @brief: set dev connect status
** @param [in] status: dev connect status
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_devSetStatus(Qth_devStatus_e status);

/**
** @brief: get dev status
** @param [out] status: dev status
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_devGetStatus_ex(Qth_devStatus_t *status);

/**
** @brief: set dev connect status
** @param [in] status: dev connect status
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_devSetStatus_ex(Qth_devStatusType_e type, qbool status);

/**
** @brief: get dev current action
** @param [out] status: dev action
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_devGetAction(Qth_devAction_e *action);

/**
** @brief: dev event post
** @param [in] event: dev event type
** @param [in] code: dev event code
** @return: none
** @note: none
**/
void Qth_devEventPost(Qth_devEvent_e event, oprt_ret code);

#ifdef __cplusplus
}
#endif

#endif /* __QTH_DEV_H__ */
