/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.03.07
** @brief : the implements of DMP cmd processing
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_CMD_H__
#define __QTH_CMD_H__

#include "qth_link.h"
#include "quos_socket.h"
#include "qhal_types.h"
#include "qth_sdk_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef enum
{
    QTH_DPPOS_VER_1 = 0,
    QTH_DPPOS_VER_2 = 1,
    QTH_DPPOS_LEN_1 = 2,
    QTH_DPPOS_LEN_2 = 3,
    QTH_DPPOS_SUM = 4,
    QTH_DPPOS_PID_1 = 5,
    QTH_DPPOS_PID_2 = 6,
    QTH_DPPOS_CMD_1 = 7,
    QTH_DPPOS_CMD_2 = 8,
    QTH_DPPOS_DATA = 9,
} Qth_dpPos_e;

typedef enum
{
    QTH_DPCMD_TSL_REQ = 0X0011,              /* Request to get device TSL data */
    QTH_DPCMD_TSL_RSP = 0X0012,              /* Reply to the request for device TSL data */
    QTH_DPCMD_TSL_WRITE = 0X0013,            /* Request to set device TSL data */
    QTH_DPCMD_TSL_EVENT = 0X0014,            /* Report of device TSL data async*/
    QTH_DPCMD_TSL_SERVER_WRITE = 0X0015,     /* Request to set device TSL service data */
    QTH_DPCMD_TSL_SERVER_EVENT = 0X0016,     /* Report of device TSL service data */
    QTH_DPCMD_TSL_EVENT_SYNC = 0x0017,       /* Report of device TSL data sync */
    QTH_DPCMD_TSL_EVENT_SYNC_RSP = 0x0018,   /* Reply to the report of device TSL data sync */
    QTH_DPCMD_PASS_WRITE = 0X0023,           /* Request to send transparent data to device */
    QTH_DPCMD_PASS_EVENT = 0X0024,           /* Report of transparent data received from device */
    QTH_DPCMD_STATUS_REQ = 0X0031,           /* Request to get device status */
    QTH_DPCMD_STATUS_RSP = 0X0032,           /* Reply to the request for device status */
    QTH_DPCMD_STATUS_EVENT = 0X0034,         /* Report of device status */
    QTH_DPCMD_INFO_REQ = 0X0041,             /* Request to get device information */
    QTH_DPCMD_INFO_RSP = 0X0042,             /* Reply to the request for device information */
    QTH_DPCMD_INFO_EVENT = 0X0044,           /* Report of device information */
    QTH_DPCMD_EXCE_WRITE = 0X00A3,           /* Exception notification */
    QTH_DPCMD_EXCE_EVENT = 0X00A4,           /* Report of exception notification */
    QTH_DPCMD_DEV_MANAGER_WRITE = 0X00B3,    /* Device management command */
    QTH_DPCMD_DEV_CONFIG_WRITE = 0X00B4,     /* Device configuration command */
    QTH_DPCMD_DEV_BINDCODE_WRITE = 0X00B5,   /* Report device binding information */
    QTH_DPCMD_DEV_BINDCODE_RSP = 0X00B6,     /* Reply to the device binding information */
    QTH_DPCMD_DEV_CONFIG_RSP = 0X00B7,       /* Reply to the configuration management command */
    QTH_DPCMD_NTP_REQ = 0x00B8,              /* Request to synchronize server time and time zone */
    QTH_DPCMD_NTP_RSP = 0x00B9,              /* Reply to the request to synchronize server time and time zone */
    QTH_DPCMD_OTA_NOTIFY = 0X0111,           /* OTA upgrade task notification */
    QTH_DPCMD_OTA_COMFIRM = 0X0112,          /* OTA confirmation-confirmation whether to upgrade after receiving OTA upgrade task notification */
    QTH_DPCMD_OTA_FW_INFO = 0X0113,          /* Firmware information delivery */
    QTH_DPCMD_OTA_EVENT = 0X0114,            /* Report of OTA process status */
    QTH_DPCMD_OTA_REQUEST = 0X115,           /* OTA request */
    QTH_DPCMD_LOC_CFG_WRITE = 0X0121,        /* Setting location information to be reported, no longer supported */
    QTH_DPCMD_LOC_REPORT = 0X0122,           /* Report of location information */
    QTH_DPCMD_LOC_REQ = 0X0123,              /* Request to get real-time location information */
    QTH_DPCMD_LOC_RSP = 0X0124,              /* Reply to the request for real-time location information */
    QTH_DPCMD_SUB_AUTH = 0x00C0,             /* Sub-device authentication command */
    QTH_DPCMD_SUB_AUTH_RSP = 0x00C1,         /* Sub-device authentication response */
    QTH_DPCMD_SUB_LOGIN = 0x00C2,            /* Sub-device login command */
    QTH_DPCMD_SUB_LOGIN_RSP = 0x00C3,        /* Sub-device login response */
    QTH_DPCMD_SUB_LOGOUT = 0x00C4,           /* Sub-device logout command */
    QTH_DPCMD_SUB_LOGOUT_RSP = 0x00C5,       /* Sub-device logout response */
    QTH_DPCMD_SUB_UNAUTH_EVENT = 0x00C6,     /* Sub-device unauthorization event */
    QTH_DPCMD_SUB_UNAUTH_EVENT_RSP = 0x00C7, /* Sub-device unauthorization event response */
    QTH_DPCMD_SUB_OFFLINE_EVENT = 0x00C8,    /* Sub-device offline event */
    QTH_DPCMD_SUB_RESET = 0x00C9,            /* Sub-device reset command */
    QTH_DPCMD_SUB_RESET_ACK = 0x00CA,        /* Cloud reply to sub-device reset command, DS will be returned on success */
    QTH_DPCMD_SUB_RESET_ACK_ACK = 0x00CB,    /* Device notifies DMP that it has received information issued by the platform */
    QTH_DPCMD_LAN_DISCOVER_REQ = 0X7030,     /* UDP discovery of devices on the LAN */
    QTH_DPCMD_LAN_DISCOVER_RSP = 0X7031,     /* UDP response to LAN discovery request */
    QTH_DPCMD_LAN_RANDOM_REQ = 0x7032,       /* LAN login random request */
    QTH_DPCMD_LAN_RANDOM_RSP = 0x7033,       /* LAN login random response */
    QTH_DPCMD_LAN_APP_AUTH_REQ = 0x7034,     /* LAN APP login request */
    QTH_DPCMD_LAN_APP_AUTH_RSP = 0x7035,     /* LAN APP login response */
    QTH_DPCMD_LAN_TSL_WRITE_RSP = 0x7036,    /* LAN response to physical model distribution */
    QTH_DPCMD_LAN_HB_REQ = 0x7037,           /* LAN heartbeat request */
    QTH_DPCMD_LAN_HB_RSP = 0x7038,           /* LAN heartbeat response */
    QTH_DPCMD_LAN_HB_CONTROL = 0x7039,       /* LAN heartbeat control request */
    QTH_DPCMD_LAN_HB_CONTROL_RSP = 0x703A,   /* LAN heartbeat control response */
    QTH_DPCMD_BLE_CFG_QUE = 0x7010,          /* Configure router */
    QTH_DPCMD_BLE_CFG_ANS = 0x7011,          /* Configure router response */
    QTH_DPCMD_BLE_SSID_QUE = 0x7012,         /* Get router scan list */
    QTH_DPCMD_BLE_SSID_ANS = 0x7013,         /* Get router scan list response */
    QTH_DPCMD_BLE_CON_REQ = 0x7014,          /* Connection status report */
    QTH_DPCMD_BLE_APP_REG = 0x7017,
    QTH_DPCMD_BLE_APP_REG_RSP= 0x7018,
    #if (1 == CONFIG_CLOUD_ENABLE_WIFI_SWITCH)
    QTH_DPCMD_SCAN_WIFI_LIST_REQ = 0x7051,   /* scan wifi  list  request*/
    QTH_DPCMD_SCAN_WIFI_LIST_RSP = 0x7052,   /* scan wifi  list  response*/
    QTH_DPCMD_SCAN_WIFI_LIST_REP = 0x7053,   /* Report scan wifi  list */
    QTH_DPCMD_SCAN_WIFI_LIST_ANS = 0x7054,   /* Report scan wifi  list  answer*/
    QTH_DPCMD_SWITCH_WIFI_REQ = 0x7055,      /* switch wifi  request*/
    QTH_DPCMD_SWITCH_WIFI_RSP = 0x7056,      /* switch wifi  response*/
    QTH_DPCMD_BLE_UNBINDING_REQ = 0x7063,      /*ble unbinding data report*/
    QTH_DPCMD_BLE_UNBINDING_REQ_RSP = 0x7064,  /*ble unbinding data response*/
    #endif
    QTH_DPCMD_BLE_TIME_ALIGNED_REQ = 0x7060,
    QTH_DPCMD_BLE_TIME_ALIGNED_RSP = 0x7061,
    QTH_DPCMD_BLE_TIME_ALIGNED_NOTIFY = 0x7062,
} Qth_dpCmd_e;

typedef enum
{
    QTH_DPID_EXCE_ERRCODE = 1, /* Exception error code */
    QTH_DPID_EXCE_PKGID = 2,   /* ID of the exception package */
    QTH_DPID_EXCE_PK = 3,      /* Product key of the exception device */
    QTH_DPID_EXCE_DK = 4,      /* Device key of the exception device */
} Qth_dpExcept_e;

typedef enum
{
    QTH_SERVER_ERR_PROTOCOL = 1,      /* Protocol header and version number error */
    QTH_SERVER_ERR_LEN = 2,           /* Data field length check failed */
    QTH_SERVER_ERR_CRC = 3,           /* Checksum check failed */
    QTH_SERVER_ERR_CMD = 4,           /* Invalid command */
    QTH_SERVER_ERR_UNFORMAT_FAIL = 5, /* Unable to parse data field */
} Qth_serverExcept_e;

typedef enum
{
    QTH_DPID_DEV_DNS = 1,            /* DNS information */
    QTH_DPID_DEV_DOMAIN = 2,         /* DNS domain name */
    QTH_DPID_DEV_IP = 3,             /* IP address of the DNS */
    QTH_DPID_DEV_PORT = 4,           /* Port number of the DNS */
    QTH_DPID_DEV_SECRET = 5,         /* Secret key of the device */
    QTH_DPID_DEV_SESSIONKEY = 6,     /* Session key of the device */
    QTH_DPID_DEV_PK = 7,             /* Product key */
    QTH_DPID_DEV_PS = 8,             /* Product secret */
    QTH_DPID_DEV_REAUTH = 9,         /* Authentication identifier */
    QTH_DPID_DEV_NEW_SECRET = 10,    /* New secret key of the device */
    QTH_DPID_DEV_BIND_CODE = 11,     /* Device binding information bindcode report */
    QTH_DPID_ENCRYPT_DS = 12,        /* Device secret encrypted with AES */
    QTH_DPID_ENCRYPT_PS = 13,        /* Product secret encrypted with AES */
    QTH_DPID_ENCRYPT_DS_NEW = 14,    /* New device secret encrypted with AES */
    QTH_DPID_DEV_BIND_SECRET = 15,   /* Device binding information bindsecret report */
    QTH_DPID_DEV_RESET = 20,
    QTH_DPID_DEV_RESET_RESULT = 21,  /* The reset result of the device with one machine and one password, 0 indicates success */
    QTH_DPID_DEV_BIND_RESULT = 24,   /* Device binding information report result */
    QTH_DPID_DEV_RESET_NETWORK = 35, /* Device is removed and re-enters network configuration mode */
} Qth_dpidDevConfig_e;

typedef struct
{
    quint16_t head;
    quint8_t sum;
    quint16_t pkgId;
    quint16_t cmd;
    quint16_t payloadLen;
    quint8_t *payload;
} Qth_pkg_t;

/**
** @brief: convert buf data to pkg
** @param [in] buf: data
** @param [in] len: data len
** @param [out] pkg: pkg frame
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: remove header repeat 0x55, check len and crc, convert to pkg
**/
oprt_ret Qth_cmdFormatPkg(quint8_t *buf, quint32_t len, Qth_pkg_t *pkg);

/**
** @brief: generate pkg
** @param [out] buf: pointer of generated pkg
** @param [out] buf_len: len of generated pkg
** @param [in] pkgId: pkg id
** @param [in] cmd: pkg cmd
** @param [in] cmd: pkg cmd
** @param [in] payload: pkg payload
** @param [in] payloadLen: pkg payload len
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: add header repeat 0x55, add len and crc, last generate pkg
**/
oprt_ret Qth_cmdGenPkg(quint8_t **buf, quint32_t *buf_len, quint16_t pkgId, quint16_t cmd, quint8_t *payload, quint32_t payloadLen);

/**
** @brief: handle pkg
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkg: pkg
** @return: void
** @note: none
**/
void Qth_cmdHandle(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, Qth_pkg_t *pkg);

/**
** @brief: send system except
** @param [in] devAttr: device attr
** @param [in] errcode: error code
** @param [in] cmd: cmd
** @param [in] pkgId: pkgId
** @param [in] pk: product key
** @param [in] ps: product secret
** @return: >= 0 on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
qint32_t Qth_cmdSendSysExcept(Qth_linkDevAttr_t *devAttr, qint32_t errcode, quint16_t pkgId, char *pk, char *dk);

/**
** @brief: recv read phymodel command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: payload
** @param [in] payloadLen: payloadLen len
** @return: void
** @note: none
**/
void Qth_cmdRecvReadTsl(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv write phymodel command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: payload
** @param [in] payloadLen: payloadLen len
** @return: void
** @note: none
**/
void Qth_cmdRecvWriteTsl(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);
/**
** @brief: recv write phymodel server command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: payload
** @param [in] payloadLen: payloadLen len
** @return: void
** @note: none
 */
void Qth_cmdRecvWriteTslServer(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv write trans command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: payload
** @param [in] payloadLen: payloadLen len
** @return: void
** @note: none
**/
void Qth_cmdRecvWriteTrans(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: send tsl request
** @param [in] mode: send mode
** @param [in] ttlvHead: send tsl head
** @param [out] pkgId: send package id, returns the currently sent message Id so that the final sent result can be compared in the callback function
** @param [in] sendCb: send callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: When the parameter mode is equal to 0, the success returned by the callback function only represents that the underlying socket has successfully sent data, and cannot ensure that the data has reached the other end.
**/
oprt_ret Qth_cmdSendTsl(Qth_sendMode_e mode, void *ttlvHead, quint16_t *pkgId, Qth_sendCb_f sendCb);

/**
** @brief: send transparent request
** @param [in] mode: send mode
** @param [in] value: transparent data
** @param [in] valLen: data len
** @param [out] pkgId: send package id, returns the currently sent message Id so that the final sent result can be compared in the callback function
** @param [in] sendCb: send callback
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: When the parameter mode is equal to 0, the success returned by the callback function only represents that the underlying socket has successfully sent data, and cannot ensure that the data has reached the other end.
**/
oprt_ret Qth_cmdSendTrans(Qth_sendMode_e mode, quint8_t *value, quint32_t valLen, quint16_t *pkgId, Qth_sendCb_f sendCb);

/**
** @brief: check recv pkg
** @param [in] buf: recv buf
** @param [in] len: buf length
** @param [out] startAddr: after check , start address in buf
** @param [out] actualLen: after check ,actual data length
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: 
**/
oprt_ret Qth_cmdCheckPkg(quint8_t *buf, quint32_t len,qint32_t *startAddr,quint32_t*actualLen);



#ifdef __cplusplus
}
#endif

#endif /* __QTH_CMD_H__ */
