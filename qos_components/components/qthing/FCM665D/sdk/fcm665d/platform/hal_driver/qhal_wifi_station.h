/**
 * @file qhal_wifi_station.h
 * @version 0.0.1
 * @date 2023.03.08
 * @brief the implements of WIFI station
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_WIFI_STATION_H__
#define __QHAL_WIFI_STATION_H__

#include "qhal_types.h"
#include "qhal_wifi_base.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Wi-Fi fast connect AP information structure
     */
    typedef struct
    {
        quint32_t len;    /**< Length of data */
        quint8_t data[0]; /**< Fast connect data (variable length) */
    } Qhal_wifi_fastConnectedApInfo_t;

    /**
     * @brief Wi-Fi country codes
     */
    typedef enum
    {
        QHAL_WIFI_COUNTRY_CODE_CN, /**< China */
        QHAL_WIFI_COUNTRY_CODE_US, /**< United States */
        QHAL_WIFI_COUNTRY_CODE_JP, /**< Japan */
        QHAL_WIFI_COUNTRY_CODE_EU  /**< European Union */
    } Qhal_wifi_countryCode_e;

    /**
     * @brief Wi-Fi station connection status
     */
    typedef enum
    {
        QHAL_WIFI_STATION_STAT_IDLE = 0,     /**< Idle state */
        QHAL_WIFI_STATION_STAT_CONNECTING,   /**< Connecting to AP */
        QHAL_WIFI_STATION_STAT_PASSWD_WRONG, /**< Password incorrect */
        QHAL_WIFI_STATION_STAT_NO_AP_FOUND,  /**< No AP found */
        QHAL_WIFI_STATION_STAT_CONN_FAIL,    /**< Connection failed */
        QHAL_WIFI_STATION_STAT_CONN_SUCCESS, /**< Connection successful */
        QHAL_WIFI_STATION_STAT_GOT_IP        /**< IP address obtained */
    } Qhal_wifi_stationStat_e;

    /**
     * @brief Set Wi-Fi country code
     * @param[in] code Country code
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function sets the regulatory domain for Wi-Fi operation
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_setCountryCode(Qhal_wifi_countryCode_e code);

    /**
     * @brief Set Wi-Fi low power mode
     * @param[in] enable Enable or disable low power mode (TRUE to enable, FALSE to disable)
     * @param[in] dtim DTIM (Delivery Traffic Indication Message) interval
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note In low power mode, the Wi-Fi module wakes up periodically based on DTIM interval
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_setLowpowerMode(qbool enable, quint8_t dtim);

    /**
     * @brief Connect Wi-Fi to an access point with SSID and password
     * @param[in] ssid AP SSID (network name)
     * @param[in] passwd AP password
     * @param[in] bssid AP BSSID (MAC address, can be NULL for any BSSID)
     * @param[in] pdpcid PDP context ID for network connectivity
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function initiates connection to the specified access point
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_stationConnect(char *ssid, char *passwd, char *bssid, quint8_t pdpcid);

    /**
     * @brief Disconnect Wi-Fi from connected access point
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function disconnects from the currently connected access point
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_stationDisconnect(void);

    /**
     * @brief Get AP information for fast connection
     * @param[out] info Pointer to store fast connect AP information
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function retrieves information needed for fast reconnection to the same AP
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_getFastConnectApInfo(Qhal_wifi_fastConnectedApInfo_t **info);

    /**
     * @brief Connect Wi-Fi using fast connect information
     * @param[in] info Fast AP connection information
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function uses previously stored information to quickly reconnect to an AP
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_stationFastConnect(Qhal_wifi_fastConnectedApInfo_t *info);

    /**
     * @brief Get Wi-Fi SSID of connected access point
     * @param[out] mac Pointer to store BSSID (6 bytes MAC address)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function retrieves the MAC address of the connected access point
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_stationGetSsid(char ssid[QHAL_WIFI_SSID_LEN + 1]);

    /**
     * @brief Get Wi-Fi BSSID of connected access point
     * @param[out] mac Pointer to store BSSID (6 bytes MAC address)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function retrieves the MAC address of the connected access point
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_stationGetBssid(quint8_t *mac);

    /**
     * @brief Get Wi-Fi connection RSSI
     * @param[out] rssi Pointer to store RSSI value (in dBm)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note RSSI indicates the strength of the received signal from the access point
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_stationGetRssi(qint8_t *rssi);

    /**
     * @brief Get Wi-Fi station work status
     * @param[out] stat Pointer to store Wi-Fi station connection status
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function retrieves the current connection status of the Wi-Fi station
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_stationGetStatus(Qhal_wifi_stationStat_e *stat);

    /**
     * @brief Scan current environment and obtain AP information
     * @param[in] ssid Specific SSID to scan for (NULL means scan all APs)
     * @param[out] ap_ary Pointer to store array of AP information
     * @param[out] num Pointer to store number of APs found
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note If ssid == NULL means scan all APs, otherwise means scan for the specific SSID
     *       The caller is responsible for freeing the memory using Qhal_wifi_releaseAp()
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_scanAp(char *ssid, Qhal_wifi_apInfo_t **ap_ary, quint32_t *num);

    /**
     * @brief Does it support scanning for Access Points (APs) in Station (STA) mode
     * @return TRUE if supported, FALSE otherwise
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    qbool Qhal_wifi_getStaScanSupported(void);

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_WIFI_STATION_H__ */