/*************************************************************************
** @author : larry.chen
** @version : 0.0.1
** @date : 2023.03.28
** @brief : the implements of ble processing
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_BLE_H__
#define __QTH_BLE_H__

#include "qth_link.h"
#include "quos_socket.h"
#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define QTH_SERVICE_UUID0 0x18
#define QTH_SERVICE_UUID1 0x0A

#define QTH_CHAR_CTRL_UUID0 0x9C
#define QTH_CHAR_CTRL_UUID1 0x40

#define QTH_CHAR_DEBUG_UUID0 0x9C
#define QTH_CHAR_DEBUG_UUID1 0x41

#define QTH_BLE_ADV_INTERVAL_MIN 160
#define QTH_BLE_ADV_INTERVAL_MAX 160
#define QTH_BLE_ADV_CHANNEL_MAP 7
#define QTH_BLE_ADV_DURATION 0

#define QTH_BLE_CONN_INTERVAL_MIN 24 //12 //6*1.25ms=7.5ms
#define QTH_BLE_CONN_INTERVAL_MAX 40 //12
#define QTH_BLE_CONN_SLAVE_LATENCY 0
#define QTH_BLE_CONN_TIMEOUT 600


#define QTH_BLE_CHECK_CON_TIMEOUT_MS (10*SWT_ONE_SECOND)

#define QTH_BLE_DECLARATION_PRIMARY_SERVICE                  \
    {                                                        \
        0x00, 0x28, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 \
    }
#define QTH_BLE_DECLARATION_CHARACTERISTIC                   \
    {                                                        \
        0x03, 0x28, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 \
    }
#define QTH_BLE_DECLARATION_CCC                              \
    {                                                        \
        0x02, 0x29, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 \
    }
#define QTH_BLE_UUID_CHARACTERISTIC_CTRL                                                               \
    {                                                                                                  \
        QTH_CHAR_CTRL_UUID1, QTH_CHAR_CTRL_UUID0, 0, 0, 0x34, 0x56, 0, 0, 0, 0, 0x28, 0x37, 0, 0, 0, 0 \
    }

oprt_ret Qth_bleEventInit(void);

/**
** @brief: ble init
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_bleInit(void);

/**
** @brief: start or update ble adv
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_bleStartAdv(void);

/**
** @brief: stop ble adv
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_bleStopAdv(void);

/**
** @brief: ble link send data
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] mode: mode
** @param [in] payload: data
** @param [in] payloadLen: data len
** @param [in] sendCb: send callback
** @param [in] recvCb: recv callback
** @param [in] isAck: is ack
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
qint32_t Qth_bleSendData(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, Qth_sendMode_e mode, quint8_t *payload, quint32_t payloadLen, Quos_socketSendNodeCb_f sendCb, Quos_socketRecvNodeCb_f recvCb, qbool isAck);

/**
** @brief: recv net cfg command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_bleRecvNetCfg(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: get ble connect status
** @param : none
** @return: TRUE is connect, FALSE is disconnect
** @note: none
**/
qbool Qth_bleGetConnStatus(void);

/**
** @brief: stop ble connect 
** @param : none
** @return:  OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_bleStopConnect(void);

/**
** @brief: disable the ble function
** @param : none
** @return:  OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: which needs to be called before Qth_devInit
**/
oprt_ret Qth_bleDisable(void);

/**
** @brief: delete check connect timer 
** @param : none
** @return:  OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_bleDelCheckConnTimer(void);

#ifdef __cplusplus
}
#endif

#endif