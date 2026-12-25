/**
 * @file qhal_ble_client.h
 * @version 0.0.1
 * @date 2023.03.08
 * @brief BLE client HAL driver interface
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_BLE_CLIENT_H__
#define __QHAL_BLE_CLIENT_H__

#include "qhal_types.h"
#include "qhal_ble_base.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief BLE scan parameters structure
     */
    typedef struct
    {
        quint8_t filter_en;   /**< Filter enable flag (1: enabled, 0: disabled) */
        quint8_t channel_map; /**< Channel map (bitmask: bit0=channel 37, bit1=channel 38, bit2=channel 39) */
        quint16_t interval;   /**< Scan interval in 0.625ms units (valid range: 0x0004 to 0x4000) */
        quint16_t window;     /**< Scan window in 0.625ms units (valid range: 0x0004 to 0x4000, must be <= interval) */
    } Qhal_ble_scanParam_t;

    /**
     * @brief Start BLE scanning
     * @param[in] actv_idx Active index for the scanning operation
     * @param[in] scan_param Pointer to scan parameters structure
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function initiates BLE scanning with the specified parameters
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_ble_scanStart(quint8_t actv_idx, Qhal_ble_scanParam_t *scan_param);

    /**
     * @brief Stop BLE scanning
     * @param[in] actv_idx Active index of the scanning operation to stop
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function stops an ongoing BLE scanning operation
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_ble_scanStop(quint8_t actv_idx);

    /**
     * @brief Create BLE connection
     * @param[in] actv_idx Active index for the connection
     * @param[in] con_interval Connection interval in 1.25ms units
     * @param[in] con_latency Connection latency (number of connection events)
     * @param[in] sup_to Supervision timeout in 10ms units
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function configures connection parameters before establishing a connection
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_ble_createConn(quint8_t actv_idx, quint16_t con_interval, quint16_t con_latency, quint16_t sup_to);

    /**
     * @brief Set device address for connection
     * @param[in] actv_idx Active index for the connection
     * @param[in] bdaddr Pointer to BLE device address (6 bytes)
     * @param[in] addr_type Address type (0: public, 1: random)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function sets the target device address before initiating a connection
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_ble_setConnectDevAddr(quint8_t actv_idx, quint8_t *bdaddr, quint8_t addr_type);

    /**
     * @brief Start BLE connection procedure
     * @param[in] actv_idx Active index for the connection to start
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function initiates the connection process to a previously configured device
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_ble_startConn(quint8_t actv_idx);

    /**
     * @brief Stop BLE connection procedure
     * @param[in] actv_idx Active index for the connection to stop
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function cancels an ongoing connection attempt
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_stopConn(quint8_t actv_idx);

    /**
     * @brief Set GATT MTU size
     * @param[in] conn_idx Connection index
     * @param[in] mtu_size MTU size in bytes (valid range: 23-517)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function sets the Maximum Transmission Unit size for GATT transactions
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_ble_gattMtuSet(quint8_t conn_idx, quint16_t mtu_size);

    /**
     * @brief Disconnect GATT client connection
     * @param[in] conn_idx Connection index to disconnect
     * @param[in] reason Disconnection reason code
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function terminates an established BLE connection with the specified reason
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ble_gattcDisconnect(quint8_t conn_idx, quint8_t reason);

    /**
     * @brief Read service data from GATT server by attribute handle
     * @param[in] conn_idx Connection index
     * @param[in] handle Attribute handle to read from
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function requests to read data from a specific attribute on the GATT server
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_ble_gattcReadServiceDataReq(quint8_t conn_idx, quint16_t handle);

    /**
     * @brief Write service data to GATT server
     * @param[in] conn_idx Connection index
     * @param[in] handle Attribute handle to write to
     * @param[in] data_len Length of data to write in bytes
     * @param[in] data Pointer to data to write
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function writes data to a specific attribute on the GATT server
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_ble_gattcWriteServiceDataReq(quint8_t conn_idx, quint16_t handle, quint16_t data_len, quint8_t *data);

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_BLE_CLIENT_H__ */