/**
 * @file qhal_wifi_base.h
 * @version 0.0.1
 * @date 2023.03.08
 * @brief the implements of wifi
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_WIFI_BASE_H__
#define __QHAL_WIFI_BASE_H__

#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define QHAL_WIFI_SSID_LEN 32   /**< Maximum length of Wi-Fi SSID */
#define QHAL_WIFI_PASSWD_LEN 64 /**< Maximum length of Wi-Fi password */
#define QHAL_WIFI_MAC_LEN 6     /**< Length of Wi-Fi MAC address in bytes */

    /**
     * @brief Wi-Fi events
     */
    typedef enum
    {
        QHAL_WIFI_EVENT_READY = 0,           /**< Wi-Fi ready */
        QHAL_WIFI_EVENT_STA_START,           /**< Station start */
        QHAL_WIFI_EVENT_STA_STOP,            /**< Station stop */
        QHAL_WIFI_EVENT_STA_CONNECTED,       /**< Station connected to AP */
        QHAL_WIFI_EVENT_STA_DISCONNECTED,    /**< Station disconnected from AP */
        QHAL_WIFI_EVENT_STA_AUTHMODE_CHANGE, /**< The auth mode of AP connected by station changed */
        QHAL_WIFI_EVENT_STA_GTK_REKEY,       /**< Station in GTK rekey */
        QHAL_WIFI_EVENT_STA_GOT_IP,          /**< Station got IP from connected AP */
        QHAL_WIFI_EVENT_STA_LOST_IP,         /**< Station lost IP and the IP is reset to 0 */
        QHAL_WIFI_EVENT_STA_4WAY_HS_FAIL,    /**< Station 4-Way Handshake failed, pre-shared key may be incorrect */
        QHAL_WIFI_EVENT_STA_WPS_ER_SUCCESS,  /**< Station WPS succeeds in enrollee mode */
        QHAL_WIFI_EVENT_STA_WPS_ER_FAILED,   /**< Station WPS fails in enrollee mode */
        QHAL_WIFI_EVENT_STA_WPS_ER_TIMEOUT,  /**< Station WPS timeout in enrollee mode */
        QHAL_WIFI_EVENT_STA_WPS_ER_PIN,      /**< Station WPS PIN code in enrollee mode */
        QHAL_WIFI_EVENT_STA_SAE_AUTH_FAIL,   /**< Station WPA3 SAE auth fail */
        QHAL_WIFI_EVENT_STA_SCAN_NO_AP,      /**< Station scan not get AP */
        QHAL_WIFI_EVENT_STA_RENEW_IP,        /**< Station DHCP renew IP */
        QHAL_WIFI_EVENT_STA_PWD_ERROR,       /**< Station password error */
        QHAL_WIFI_EVENT_STA_BEACON_LOST,     /**< Station AP beacon lost */
        QHAL_WIFI_EVENT_STA_ASSOC_FULL,      /**< Station association full */
        QHAL_WIFI_EVENT_STA_ASSOC_FAIL,      /**< Station association fail */
        QHAL_WIFI_EVENT_STA_CONNECT_FAIL,    /**< Station connect failed, unknown reason */
        QHAL_WIFI_EVENT_AP_START = 0X81,     /**< Soft-AP start */
        QHAL_WIFI_EVENT_AP_STOP,             /**< Soft-AP stop */
        QHAL_WIFI_EVENT_AP_STACONNECTED,     /**< A station connected to soft-AP */
        QHAL_WIFI_EVENT_AP_STADISCONNECTED,  /**< A station disconnected from soft-AP */
        QHAL_WIFI_EVENT_AP_STAIPASSIGNED,    /**< Soft-AP assign an IP to a connected station */
        QHAL_WIFI_EVENT_AP_PROBEREQRECVED,   /**< Receive probe request packet in soft-AP interface */
    } Qhal_wifi_event_e;

    /**
     * @brief Wi-Fi interface types
     */
    typedef enum
    {
        QHAL_WIFI_IF_STATION = 0, /**< Station interface */
        QHAL_WIFI_IF_AP,          /**< Access Point interface */
    } Qhal_wifi_interface_e;

    /**
     * @brief Wi-Fi work modes
     */
    typedef enum
    {
        QHAL_WIFI_WORK_MODE_POWERDOWN = 0, /**< Power down mode */
        QHAL_WIFI_WORK_MODE_SNIFFER,       /**< Sniffer mode */
        QHAL_WIFI_WORK_MODE_STATION,       /**< Station mode */
        QHAL_WIFI_WORK_MODE_SOFTAP,        /**< Soft Access Point mode */
        QHAL_WIFI_WORK_MODE_STATIONAP,     /**< Station + SoftAP mode */
        QHAL_WIFI_WORK_MODE_UNKNOWN,       /**< Unknown mode */
    } Qhal_wifi_workMode_e;

    /**
     * @brief Wi-Fi AP authentication modes
     */
    typedef enum
    {
        QHAL_WIFI_AP_AUTH_MODE_OPEN = 0,     /**< Open (no authentication) */
        QHAL_WIFI_AP_AUTH_MODE_WEP,          /**< WEP authentication */
        QHAL_WIFI_AP_AUTH_MODE_WPA_PSK,      /**< WPA Pre-Shared Key */
        QHAL_WIFI_AP_AUTH_MODE_WPA2_PSK,     /**< WPA2 Pre-Shared Key */
        QHAL_WIFI_AP_AUTH_MODE_WPA_WPA2_PSK, /**< WPA/WPA2 Pre-Shared Key */
        QHAL_WIFI_AP_AUTH_MODE_WPA_WPA3_SAE, /**< WPA/WPA3 Simultaneous Authentication of Equals */
        QHAL_WIFI_AP_AUTH_MODE_UNKNOWN,      /**< Unknown authentication mode */
    } Qhal_wifi_apAuthMode_e;

    /**
     * @brief Wi-Fi AP information structure
     */
    typedef struct
    {
        quint8_t channel;                  /**< Wi-Fi channel */
        qint8_t rssi;                      /**< Received Signal Strength Indicator (in dBm) */
        quint8_t bssid[6];                 /**< Basic Service Set Identifier (MAC address of AP) */
        char ssid[QHAL_WIFI_SSID_LEN + 1]; /**< Service Set Identifier (network name) */
        quint8_t s_len;                    /**< Length of SSID */
        Qhal_wifi_apAuthMode_e security;   /**< Authentication mode */
        quint8_t resv1;                    /**< Reserved field */
        quint8_t data_len;                 /**< Length of additional data */
        quint8_t data[0];                  /**< Additional data (variable length) */
    } Qhal_wifi_apInfo_t;

    /**
     * @brief Wi-Fi IP configuration structure
     */
    typedef struct
    {
        quint8_t ip[16];   /**< IP address in string format (e.g., "192.168.1.100") */
        quint8_t mask[16]; /**< Subnet mask in string format (e.g., "255.255.255.0") */
        quint8_t gw[16];   /**< Gateway address in string format (e.g., "192.168.1.1") */
    } Qhal_wifi_ip_t;

    /**
     * @brief Wi-Fi event callback function type
     * @param[in] event Wi-Fi event type
     */
    typedef void (*Qhal_wifi_eventCb_f)(Qhal_wifi_event_e event);

    /**
     * @brief Wi-Fi sniffer callback function type
     * @param[in] buf Pointer to received data buffer
     * @param[in] len Length of received data in bytes
     * @param[in] rssi Received Signal Strength Indicator (in dBm)
     */
    typedef void (*Qhal_wifi_snifferCb_f)(quint8_t *buf, quint32_t len, qint8_t rssi);

    /**
     * @brief Set Wi-Fi station work status changed callback
     * @param[in] cb The Wi-Fi station work status changed callback
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function registers a callback to be invoked when Wi-Fi events occur
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_setEventCb(Qhal_wifi_eventCb_f cb);

    /**
     * @brief Set Wi-Fi interface work channel
     * @param[in] chan The channel to set (1-13 for 2.4GHz band)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function sets the working channel for the Wi-Fi interface
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_setCurChannel(quint8_t chan);

    /**
     * @brief Get Wi-Fi interface work channel
     * @param[out] chan Pointer to store the channel Wi-Fi works on
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function retrieves the current working channel of the Wi-Fi interface
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_getCurChannel(quint8_t *chan);

    /**
     * @brief Enable / disable Wi-Fi sniffer mode
     * @param[in] enable Enable or disable sniffer mode (TRUE to enable, FALSE to disable)
     * @param[in] cb Notify callback function for received packets
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note If enabled, Wi-Fi receives packets from air and calls the callback function
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_setSniffer(qbool enable, Qhal_wifi_snifferCb_f cb);

    /**
     * @brief Get Wi-Fi IP information
     * @param[in] interface Wi-Fi interface type (station or AP)
     * @param[out] ip Pointer to structure to store IP address information
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note When Wi-Fi works in AP+station mode, Wi-Fi has two IPs
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_getIp(Qhal_wifi_interface_e interface, Qhal_wifi_ip_t *ip);

    /**
     * @brief Set Wi-Fi MAC information
     * @param[in] interface Wi-Fi interface type (station or AP)
     * @param[in] mac Pointer to MAC address information (6 bytes)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note When Wi-Fi works in AP+station mode, Wi-Fi has two MACs
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_setMac(Qhal_wifi_interface_e interface, quint8_t mac[QHAL_WIFI_MAC_LEN]);

    /**
     * @brief Get Wi-Fi MAC information
     * @param[in] interface Wi-Fi interface type (station or AP)
     * @param[out] mac Pointer to store MAC address information (6 bytes)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note When Wi-Fi works in AP+station mode, Wi-Fi has two MACs
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_getMac(Qhal_wifi_interface_e interface, quint8_t mac[QHAL_WIFI_MAC_LEN]);

    /**
     * @brief Set Wi-Fi work mode
     * @param[in] mode Wi-Fi work mode
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function sets the operating mode of the Wi-Fi interface
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_setWorkMode(Qhal_wifi_workMode_e mode);

    /**
     * @brief Get Wi-Fi work mode
     * @param[out] mode Pointer to store Wi-Fi work mode
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function retrieves the current operating mode of the Wi-Fi interface
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_wifi_getWorkMode(Qhal_wifi_workMode_e *mode);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __QHAL_WIFI_BASE_H__ */