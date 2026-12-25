/**
 * @file qhal_wifi_ap.h
 * @version 0.0.1
 * @date 2023.03.08
 * @brief Wi-Fi SoftAP HAL driver interface
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_WIFI_AP_H__
#define __QHAL_WIFI_AP_H__

#include "qhal_types.h"
#include "qhal_wifi_base.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Wi-Fi SoftAP configuration structure
     */
    typedef struct
    {
        quint8_t ssid[QHAL_WIFI_SSID_LEN + 1];     /**< SSID of the SoftAP (network name) */
        quint8_t passwd[QHAL_WIFI_PASSWD_LEN + 1]; /**< Password for the SoftAP (network key) */
        quint8_t chan;                             /**< Wi-Fi channel (1-13 for 2.4GHz band) */
        Qhal_wifi_apAuthMode_e security;           /**< Authentication mode (security type) */
        quint8_t ssid_hidden;                      /**< SSID broadcast setting (0: visible, 1: hidden) */
        quint8_t max_conn;                         /**< Maximum number of client connections allowed */
        quint16_t ms_interval;                     /**< Beacon interval in milliseconds */
        Qhal_wifi_ip_t ip;                         /**< IP configuration for the SoftAP */
        quint8_t pdpcid;                           /**< PDP context ID for network connectivity */
    } Qhal_wifi_apCfg_t;

    /**
     * @brief Start a Wi-Fi SoftAP
     * @param[in] cfg Pointer to SoftAP configuration structure
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function initializes and starts the Wi-Fi SoftAP with the specified configuration.
     *       The SoftAP will be visible (unless hidden) and ready to accept client connections.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_startAp(Qhal_wifi_apCfg_t *cfg);

    /**
     * @brief Stop a Wi-Fi SoftAP
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function stops the Wi-Fi SoftAP and disconnects all connected clients.
     *       All SoftAP resources are released after calling this function.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_stopAp(void);

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_WIFI_AP_H__ */