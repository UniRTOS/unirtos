#ifndef __QTH_BLESECURE_H__
#define __QTH_BLESECURE_H__

#include "qth_link.h"
#include "quos_socket.h"
#include "qhal_types.h"
#include "qth_errorCode.h"

#define LQTH_BLE_SECURE LL_DBG
#define QTH_BLESECURE_RANDOM_SIZE (16)
#define QTH_BLE_RECV_BUFFER_MAXSIZE (982 * 2) 

typedef enum
{
    QTH_BLE_BINDING_LEVEL_COMMON = 1,
    QTH_BLE_BINDING_LEVEL_RESET = 2,
}Qth_bleBindingLevel_e;

typedef enum
{
    QTH_BLE_UNBINDING_LEVEL_ID = 1,
    QTH_BLE_UNBINDING_RESET_TOKEN_ID = 2,
    QTH_BLE_UNBINDING_RANDOM_ID = 3,
}Qth_bleUnbinding_e;

/**
** @brief: Get the client random value for BLE secure connection
** @param [out] random: Buffer to store the random value
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: None
**/
oprt_ret Qth_bleSecureGetClientRandom(quint8_t *random);

/**
** @brief: connect ble notify
** @param [in] chlFd: channel fd
** @param [in] socket: socket fd
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: None
**/
oprt_ret Qth_bleSecureConnect(void *chlFd, pointer_t socket);

/**
** @brief: disconnect ble 
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: None
**/
oprt_ret Qth_bleSecureDisconnected(void);

/**
** @brief: check ble is connected or not
** @return: TRUE or FALSE.TRUE means connected, FALSE means disconnected
** @note: None
**/
qbool Qth_bleSecureIsOnline(void);

/**
** @brief: get current bindcode
** @return: TRUE or FALSE.TRUE means connected, FALSE means disconnected
** @note: None
**/
char *Qth_bleSecureGetCurrentBindingCode(void);

/**
** @brief: recv request from ble app
** @return: None
** @note: None
**/
void Qth_bleSecureRecvRandomReq(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv author register from ble app
** @return: None
** @note: None
**/
void Qth_bleSecureRecvAuthRegister(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv author login from ble app
** @return: None
** @note: None
**/
void Qth_bleSecureRecvAuthLogin(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv heart beat from ble app
** @return: None
** @note: None
**/
void Qth_bleSecureRecvHeartbeat(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: recv heart beat control from ble app
** @return: None
** @note: None
**/
void Qth_bleSecureRecvHeartbeatControl(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

/**
** @brief: clear all bindings
** @return: None
** @note: None
**/
void Qth_bleSecureUnbindAll(void);


/**
** @brief: ble is login or not
** @return: TRUE is login, FALSE is offline
** @note: None
**/
qbool Qth_bleSecureIsAuth(void);

/**
** @brief: ble is offline
** @return: None
** @note: None
**/
void Qth_bleSecureOffline(void);


/**
** @brief: request unbinding
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: None
**/
oprt_ret Qth_bleSercureUnbindingReq(void);

/**
** @brief: refresh heartbeat
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: None
**/
void Qth_bleSecureHeartbeatRefresh(void);

/**
** @brief: get ble secure heartbeat interval
** @return: heartbeat interval
** @note: None
 */
oprt_ret Qth_bleSecureOnlineUnbinding(void);


#endif /* __QTH_BLESECURE_H__ */

