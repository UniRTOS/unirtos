/**
 * @file qhal_ble_server.h
 * @version 0.0.1
 * @date 2023.03.08
 * @brief BLE server HAL driver interface
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_BLE_SERVER_H__
#define __QHAL_BLE_SERVER_H__

#include "qhal_types.h"
#include "qhal_ble_base.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define QHAL_BLE_MAX_ADV_DATA_LEN (0x1F) /**< Maximum length of BLE advertising data (31 bytes) */

    /**
     * @brief BLE attribute descriptor structure
     */
    typedef struct
    {
        quint8_t uuid[16];  /**< 128-bit UUID of the attribute */
        quint16_t perm;     /**< Attribute permissions bitmask */
        quint16_t ext_perm; /**< Extended permissions bitmask */
        quint16_t max_size; /**< Maximum size of the attribute value in bytes */
    } Qhal_ble_attmDesc_t;

    /**
     * @brief BLE database configuration structure
     */
    typedef struct
    {
        quint16_t prf_task_id;       /**< Profile task ID for handling events */
        quint8_t uuid[16];           /**< Service UUID (128-bit) */
        quint8_t att_db_nb;          /**< Number of attributes in the database */
        quint16_t start_hdl;         /**< Start handle of the service */
        Qhal_ble_attmDesc_t *att_db; /**< Pointer to attribute descriptors array */
        quint16_t svc_perm;          /**< Service-level permissions bitmask */
    } Qhal_ble_dbCfg_t;

    /**
     * @brief BLE advertising parameters structure
     */
    typedef struct
    {
        quint8_t advData[QHAL_BLE_MAX_ADV_DATA_LEN];  /**< Advertising data buffer */
        quint8_t advDataLen;                          /**< Length of advertising data (0-31 bytes) */
        quint8_t respData[QHAL_BLE_MAX_ADV_DATA_LEN]; /**< Scan response data buffer */
        quint8_t respDataLen;                         /**< Length of scan response data (0-31 bytes) */
        quint8_t channel_map;                         /**< Advertising channel map (bitmask: bit0=37, bit1=38, bit2=39) */
        quint16_t interval_min;                       /**< Minimum advertising interval in 0.625ms units */
        quint16_t interval_max;                       /**< Maximum advertising interval in 0.625ms units */
        quint16_t duration;                           /**< Advertising duration in seconds (0 for continuous) */
    } Qhal_ble_advParam_t;

    /**
     * @brief BLE write request event data structure
     */
    typedef struct
    {
        quint8_t conn_idx; /**< Connection index */
        quint16_t prf_id;  /**< Profile ID */
        quint16_t att_idx; /**< Attribute index */
        quint8_t *value;   /**< Pointer to data buffer containing the written value */
        quint16_t len;     /**< Length of data in bytes */
    } Qhal_ble_writeReq_t; /* QHAL_BLE_5_WRITE_EVENT event */

    /**
     * @brief BLE advertising report data structure
     */
    typedef struct
    {
        quint8_t actv_idx;      /**< Activity index */
        quint8_t evt_type;      /**< Event type (ADV_IND, ADV_SCAN_IND, etc.) */
        quint8_t adv_addr_type; /**< Address type of advertiser (0: public, 1: random) */
        quint8_t adv_addr[6];   /**< Address of advertiser (6 bytes) */
        quint8_t data_len;      /**< Length of advertising data */
        quint8_t *data;         /**< Pointer to advertising data */
        quint8_t rssi;          /**< Received signal strength indicator in dBm */
    } Qhal_ble_recvAdv_t;       /* QHAL_BLE_5_REPORT_ADV event */

    /**
     * @brief MTU change event data structure
     */
    typedef struct
    {
        quint8_t conn_idx;  /**< Connection index */
        quint16_t mtu_size; /**< New MTU size in bytes (range: 23-517) */
    } Qhal_ble_mtuChange_t; /* QHAL_BLE_5_MTU_CHANGE event, recv peer ATT_MTU request */

    /**
     * @brief Attribute info request event structure
     */
    typedef struct
    {
        uint8_t conn_idx;    /**< Connection index */
        uint16_t prf_id;     /**< Profile ID */
        uint16_t att_idx;    /**< Attribute index */
        uint16_t length;     /**< Length of attribute value */
        uint8_t status;      /**< Request status (0: success, non-zero: error code) */
    } Qhal_ble_attInfoReq_t; /* QHAL_BLE_5_ATT_INFO_REQ */

    /**
     * @brief Connection indication event structure
     */
    typedef struct
    {
        quint8_t conn_idx;       /**< Connection index */
        quint8_t peer_addr_type; /**< Peer address type (0: public, 1: random) */
        quint8_t peer_addr[6];   /**< Peer address (6 bytes) */
    } Qhal_ble_connInd_t;        /* QHAL_BLE_5_CONNECT_EVENT event */

    /**
     * @brief Disconnection indication event structure
     */
    typedef struct
    {
        quint8_t conn_idx;  /**< Connection index */
        quint8_t reason;    /**< Disconnection reason code */
    } Qhal_ble_disconInd_t; /* QHAL_BLE_5_DISCONNECT_EVENT event */

    /**
     * @brief Transmission complete event structure
     */
    typedef struct
    {
        quint8_t status;    /**< Transmission status (0: success, non-zero: error code) */
        quint8_t operation; /**< Operation type (0: INDICATE, 1: NOTIFY) */
        quint8_t prf_id;    /**< Profile ID */
        quint16_t att_idx;  /**< Attribute index */
        quint16_t conn_idx; /**< Connection index */
    } Qhal_ble_txdone_t;    /* QHAL_BLE_5_TX_DONE event */

    typedef struct
    {
        quint16_t conn_idx;                           /**< Connection index */
        quint16_t interval_min;                       /**< Minimum connect interval in 1.25ms units */
        quint16_t interval_max;                       /**< Maximum connect  interval in 1.25ms units */
        quint16_t latency;
        quint16_t sup_to;
    } Qhal_ble_conParam_t;


    /**
     * @brief Create BLE GATT database
     * @param[in] ble_db_cfg Pointer to database configuration structure
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function creates the GATT database with the specified configuration
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_createDb(Qhal_ble_dbCfg_t *ble_db_cfg);

    /**
     * @brief Set attribute database access permissions
     * @param[in] access Access type to set (read, write, notify, etc.)
     * @param[in] enable Enable (true) or disable (false) the access
     * @return Calculated permission value combining the access type and enable status
     * @note This function is used to configure access permissions for GATT attributes
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    quint16_t Qhal_ble_setAccess(Qhal_ble_access_e access, qbool enable);

    /**
     * @brief Start BLE advertising
     * @param[in] actv_idx Advertising activity index
     * @param[in] adv_param Pointer to advertising parameters structure
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function starts BLE advertising with the specified parameters
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_advStart(quint8_t actv_idx, Qhal_ble_advParam_t *adv_param);

    /**
     * @brief Stop BLE advertising
     * @param[in] actv_idx Advertising activity index
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function stops ongoing BLE advertising
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_advStop(quint8_t actv_idx);

    /**
     * @brief Update connection parameters
     * @param[in] conn_idx Connection index
     * @param[in] intv_min Minimum connection interval in 1.25ms units
     * @param[in] intv_max Maximum connection interval in 1.25ms units
     * @param[in] latency Connection latency (number of connection events)
     * @param[in] sup_to Supervision timeout in 10ms units
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function updates the connection parameters for an established connection
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_updateParam(quint8_t conn_idx, quint16_t intv_min, quint16_t intv_max, quint16_t latency, quint16_t sup_to);

    /**
     * @brief Send notification to client
     * @param[in] conn_idx Connection index
     * @param[in] len Length of data to send in bytes
     * @param[in] buf Pointer to data buffer to send
     * @param[in] att_idx Attribute index to notify
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function sends a notification to the connected client without requiring acknowledgment
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_gattsSendNtfValue(quint8_t conn_idx, quint32_t len, const quint8_t *buf, quint16_t att_idx);

    /**
     * @brief Send indication to client
     * @param[in] conn_idx Connection index
     * @param[in] len Length of data to send in bytes
     * @param[in] buf Pointer to data buffer to send
     * @param[in] att_idx Attribute index to indicate
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function sends an indication to the connected client requiring acknowledgment
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_gattsSendIndValue(quint8_t conn_idx, quint32_t len, const quint8_t *buf, quint16_t att_idx);

    /**
     * @brief Disconnect client connection
     * @param[in] conn_idx Connection index to disconnect
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function terminates an established BLE connection
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_ble_gattsDisconnect(quint8_t conn_idx);

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_BLE_SERVER_H__ */