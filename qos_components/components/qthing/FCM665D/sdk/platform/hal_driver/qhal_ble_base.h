/**
 * @file qhal_ble_base.h
 * @version 0.0.1
 * @date 2023.03.08
 * @brief The implementation of BLE base
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_BLE_BASE_H__
#define __QHAL_BLE_BASE_H__

#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define QHAL_BLE_MAC_LEN 6 /**< BLE MAC address length in bytes */

    /**
     * @brief BLE notification events
     */
    typedef enum
    {
        QHAL_BLE_5_STACK_OK,                   /**< BLE stack initialized successfully */
        QHAL_BLE_5_WRITE_EVENT,                /**< BLE write event occurred */
        QHAL_BLE_5_READ_EVENT,                 /**< BLE read event occurred */
        QHAL_BLE_5_REPORT_ADV,                 /**< BLE advertising report received */
        QHAL_BLE_5_MTU_CHANGE,                 /**< BLE MTU size changed */
        QHAL_BLE_5_CONNECT_EVENT,              /**< BLE connection established */
        QHAL_BLE_5_ATT_INFO_REQ,               /**< BLE ATT information request */
        QHAL_BLE_5_CREATE_DB,                  /**< BLE database created */
        QHAL_BLE_5_TX_DONE,                    /**< BLE transmission completed */
        QHAL_BLE_5_INIT_CONNECT_EVENT,         /**< BLE initiated connection event */
        QHAL_BLE_5_INIT_DISCONNECT_EVENT,      /**< BLE initiated disconnection event */
        QHAL_BLE_5_INIT_CONNECT_FAILED_EVENT,  /**< BLE connection initiation failed */
        QHAL_BLE_5_SDP_REGISTER_FAILED,        /**< BLE SDP registration failed */
        QHAL_BLE_DISCONNECTED_BY_PEER,         /**< BLE disconnected by peer (BLE error code 0x13/0x14/0x15) */
        QHAL_BLE_DISCONNECTED_BY_SELF,         /**< BLE disconnected by self (BLE error code 0x16) */
        QHAL_BLE_DISCONNECTED_BY_CON_TIMEOUT,  /**< BLE disconnected by connection timeout (BLE error code 0x08/0x28) */
        QHAL_BLE_DISCONNECTED_BY_OTHER_REASON, /**< BLE disconnected by other reason */
        QHAL_BLE_CONN_PARAM_UPDATE_EVENT,
    } Qhal_ble_notice_e;

    /**
     * @brief BLE access types
     */
    typedef enum
    {
        QHAL_BLE_ACCESS_READ,          /**< Read access */
        QHAL_BLE_ACCESS_WRITE_CMD,     /**< Write command access */
        QHAL_BLE_ACCESS_WRITE_REQ,     /**< Write request access */
        QHAL_BLE_ACCESS_NTF,           /**< Notification access */
        QHAL_BLE_ACCESS_IND,           /**< Indication access */
        QHAL_BLE_ACCESS_RI,            /**< Read indication access */
        QHAL_BLE_ACCESS_CHAR_UUID_16,  /**< 16-bit characteristic UUID access */
        QHAL_BLE_ACCESS_CHAR_UUID_128, /**< 128-bit characteristic UUID access */
        QHAL_BLE_ACCESS_SVC_UUID_16,   /**< 16-bit service UUID access */
        QHAL_BLE_ACCESS_SVC_UUID_128,  /**< 128-bit service UUID access */
    } Qhal_ble_access_e;               /* set att db permit */

    /**
     * @brief BLE activity states
     */
    typedef enum
    {
        QHAL_BLE_ACTV_IDLE,             /**< BLE activity idle state */
        QHAL_BLE_ACTV_ADV_CREATED,      /**< BLE advertising created */
        QHAL_BLE_ACTV_ADV_STARTED,      /**< BLE advertising started */
        QHAL_BLE_ACTV_SCAN_CREATED,     /**< BLE scanning created */
        QHAL_BLE_ACTV_SCAN_STARTED,     /**< BLE scanning started */
        QHAL_BLE_ACTV_INIT_CREATED,     /**< BLE initialization created */
        QHAL_BLE_ACTV_PER_SYNC_CREATED, /**< BLE periodic synchronization created */
    } Qhal_ble_actvState_e;

    /**
     * @brief BLE notification callback function prototype
     * @param[in] notice BLE notification event type
     * @param[in] param Pointer to event-specific parameter data
     */
    typedef void (*Qhal_ble_noticeCb_f)(Qhal_ble_notice_e notice, void *param);

    /**
     * @brief Initialize BLE subsystem
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function initializes the BLE stack and hardware
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_init(void);

    /**
     * @brief Deinitialize BLE subsystem
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function deinitializes the BLE stack and releases resources
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_deinit(void);

    /**
     * @brief Set BLE event notification callback
     * @param[in] func Pointer to the BLE notification callback function
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function registers a callback to receive BLE events
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_setNoticeCb(Qhal_ble_noticeCb_f func);

    /**
     * @brief Get idle activity handle index
     * @return Idle activity handle index
     * @note This function returns an available activity index for BLE operations
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    quint8_t Qhal_ble_getIdleActvIdxHandle(void);

    /**
     * @brief Get BLE activity state
     * @param[in] actv_idx Activity index to query
     * @return Current activity state of the specified index
     * @note This function retrieves the current state of a BLE activity
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    Qhal_ble_actvState_e Qhal_ble_actvStateGet(quint8_t actv_idx);

    /**
     * @brief Get GATT MTU size
     * @param[in] conn_idx Connection index
     * @return GATT MTU size in bytes
     * @note This function returns the maximum transmission unit size for the specified connection
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    quint16_t Qhal_ble_gattMtuGet(quint8_t conn_idx);

    /**
     * @brief Set BLE MAC address
     * @param[in] mac Pointer to MAC address (6 bytes)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function sets the BLE device MAC address
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_setMac(quint8_t mac[QHAL_BLE_MAC_LEN]);

    /**
     * @brief Get BLE MAC address
     * @param[out] mac Pointer to buffer to store MAC address (6 bytes)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function retrieves the current BLE device MAC address
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_getMac(quint8_t mac[QHAL_BLE_MAC_LEN]);

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_BLE_BASE_H__ */