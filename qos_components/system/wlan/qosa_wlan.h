/*****************************************************************/ /**
* @file qosa_wlan.h
* @brief WLAN (STA / soft-AP / APSTA) interface for UniRTOS
* @date 2026-11-24
*
* @copyright Copyright (c) 2023 Quectel Wireless Solution, Co., Ltd.
* All Rights Reserved. Quectel Wireless Solution Proprietary and Confidential.
*
* @par EDIT HISTORY FOR MODULE
* <table>
* <tr><th>Date</th><th>Version</th><th>Author</th><th>Description</th></tr>
* <tr><td>2026-11-24</td><td>1.0</td><td>-</td><td>Add file comments</td></tr>
* </table>
**********************************************************************/
#ifndef __QOSA_WLAN_H__
#define __QOSA_WLAN_H__

#include "qosa_def.h"

#ifdef __cplusplus
extern "C" {
#endif

/** SSID buffer size in bytes, including NUL for a 32-byte SSID */
#define QOSA_WLAN_SSID_MAX_LEN          (33U)
/** Minimum passphrase length in bytes; open networks use an empty password */
#define QOSA_WLAN_PWD_MIN_LEN           (8U)
/** Password length limit in bytes; usable length also depends on buffer capacity */
#define QOSA_WLAN_PWD_MAX_LEN           (64U)
/** Size of a BSSID in bytes */
#define QOSA_WLAN_BSSID_SIZE            (6U)
/** Size of a MAC address in bytes */
#define QOSA_WLAN_MAC_SIZE              (6U)
/** Maximum length of a buffer holding a MAC address */
#define QOSA_WLAN_MAC_STR_MAX_LEN       (16U)
/** Maximum length of an IPv4 address string, including the terminating NUL */
#define QOSA_WLAN_IPV4_ADDR_LEN         (16U)
/** Maximum length of an IP address string, including the terminating NUL */
#define QOSA_WLAN_DNS_ADDR_LEN          (46U)
/** EAP identity buffer capacity in bytes */
#define QOSA_WLAN_IDENTITY_MAX_LEN      (64U)
/** EAP password buffer capacity in bytes */
#define QOSA_WLAN_WPA2_PASSWORD_MAX_LEN (128U)
/** Maximum number of IPv6 addresses carried by a configuration */
#define QOSA_WLAN_MAX_IPV6_ADDRESSES    (3U)
/** Base value of the WLAN error codes, derived from the WiFi component ID */
#define QOSA_WLAN_ERRCODE_BASE          ((qosa_uint32_t)QOSA_COMPONENT_WIFI << 16)

/**
 * @enum qosa_wlan_errcode_e
 * @brief Error codes for the WLAN function component
 */
typedef enum
{
    QOSA_WLAN_SUCCESS = 0,                              /*!< Execution successful */
    QOSA_WLAN_EXECUTE_ERR = 1 | QOSA_WLAN_ERRCODE_BASE, /*!< Execution failed, e.g. radio busy or driver error */
    QOSA_WLAN_INVALID_PARAM_ERR,                        /*!< Invalid parameter, e.g. NULL pointer, out of range or over-length */
    QOSA_WLAN_NOT_SUPPORTED_ERR,                        /*!< Configuration or feature not supported by the platform */
} qosa_wlan_errcode_e;

/**
 * @enum qosa_wlan_mode_e
 * @brief WLAN working modes
 */
typedef enum
{
    QOSA_WLAN_MODE_STA = 0,   /*!< Station mode */
    QOSA_WLAN_MODE_AP = 1,    /*!< Soft-AP mode */
    QOSA_WLAN_MODE_APSTA = 2, /*!< Station and soft-AP coexist */
    QOSA_WLAN_MODE_MAX = 3,   /*!< Boundary value, not a valid mode */
} qosa_wlan_mode_e;

/**
 * @enum qosa_wlan_security_type_e
 * @brief WLAN security types
 */
typedef enum
{
     QOSA_WLAN_SECURITY_NONE = 0,               /*!< Open network, no security */
    QOSA_WLAN_SECURITY_WEP = 1,                /*!< WEP */
     QOSA_WLAN_SECURITY_WPA = 2,                /*!< WPA */
     QOSA_WLAN_SECURITY_WPA2 = 3,               /*!< WPA2 */
     QOSA_WLAN_SECURITY_WPA_WPA2_MIXED = 4,     /*!< WPA/WPA2 mixed mode */
     QOSA_WLAN_SECURITY_WPA3_SAE = 5,           /*!< WPA3-SAE */
    QOSA_WLAN_SECURITY_WPA2_WPA3_SAE_MIXED = 6, /*!< WPA2/WPA3-SAE mixed mode */
     QOSA_WLAN_SECURITY_OWE = 7,                /*!< OWE (Opportunistic Wireless Encryption) */
     QOSA_WLAN_SECURITY_WPA2_ENTERPRISE = 8,    /*!< WPA2-Enterprise */
     QOSA_WLAN_SECURITY_WPA3_ENTERPRISE = 9,    /*!< WPA3-Enterprise */
     QOSA_WLAN_SECURITY_MAX,                    /*!< Boundary value, not a valid security type */
} qosa_wlan_security_type_e;

/**
 * @enum qosa_wlan_eap_type_e
 * @brief EAP authentication types, used by qosa_wlan_start_with_eap()
 */
typedef enum
{
    QOSA_WLAN_EAP_TLS = 0,           /*!< EAP-TLS */
    QOSA_WLAN_EAP_TTLS_MSCHAPV2 = 1, /*!< EAP-TTLS/MSCHAPv2 */
    QOSA_WLAN_EAP_MAX = 2,           /*!< Boundary value, not a valid type */
} qosa_wlan_eap_type_e;

/**
 * @enum qosa_wlan_peap_type_e
 * @brief PEAP sub-types, used by qosa_wlan_start_with_eap()
 */
typedef enum
{
    QOSA_WLAN_PEAP_TLS = 0,       /*!< PEAP-TLS */
    QOSA_WLAN_PEAP_MSCHAPV2 = 1,  /*!< PEAP-MSCHAPv2 */
    QOSA_WLAN_PEAP_GTC = 2,       /*!< PEAP-GTC */
    QOSA_WLAN_PEAP_MAX = 3,       /*!< Boundary value, not a valid type */
} qosa_wlan_peap_type_e;

/**
 * @enum qosa_wlan_ip_type_e
 * @brief IP address family
 */
typedef enum
{
    QOSA_WLAN_IP_TYPE_INVALID = 0, /*!< Not a valid IP string */
    QOSA_WLAN_IP_TYPE_V4 = 0x01,   /*!< IPv4 */
    QOSA_WLAN_IP_TYPE_V6 = 0x02,   /*!< IPv6 */
    QOSA_WLAN_IP_TYPE_ANY = 0x03,  /*!< Either IPv4 or IPv6 */
} qosa_wlan_ip_type_e;

/**
 * @enum qosa_wlan_address_type_e
 * @brief How the IP address is obtained
 */
typedef enum
{
    QOSA_WLAN_ADDR_TYPE_STATIC = 0, /*!< Static address */
    QOSA_WLAN_ADDR_TYPE_DHCP = 1,   /*!< Obtained dynamically */
    QOSA_WLAN_ADDR_TYPE_LLA = 2,    /*!< Link-local address */
} qosa_wlan_address_type_e;

/**
 * @enum qosa_wlan_evt_e
 * @brief WLAN status events reported to qosa_wlan_event_cb
 *
 * @note Reported events and their order depend on the platform.
 */
typedef enum
{
    QOSA_WLAN_EVT_STA_IDLE = 0,           /*!< Station idle */
    QOSA_WLAN_EVT_STA_CONNECTING,         /*!< Station starts connecting */
    QOSA_WLAN_EVT_STA_BEACON_LOSE,        /*!< Disconnected because the AP beacon was lost */
    QOSA_WLAN_EVT_STA_PASSWORD_WRONG,     /*!< Disconnected because the password is wrong */
    QOSA_WLAN_EVT_STA_NO_AP_FOUND,        /*!< Disconnected because the target AP was not found */
    QOSA_WLAN_EVT_STA_DISCONNECTED,       /*!< Station disconnected */
    QOSA_WLAN_EVT_STA_CONNECT_FAILED,     /*!< Station failed to connect */
    QOSA_WLAN_EVT_STA_CONNECTED,          /*!< Station associated with the AP */
    QOSA_WLAN_EVT_STA_GOT_IP,             /*!< Station obtained an IP address */
    QOSA_WLAN_EVT_AP_STARTED,             /*!< Soft-AP started */
    QOSA_WLAN_EVT_AP_ASSOCIATED,          /*!< A station associated */
    QOSA_WLAN_EVT_AP_CONNECTED,           /*!< A station connected to the soft-AP */
    QOSA_WLAN_EVT_AP_DISCONNECTED,        /*!< A station left the soft-AP */
    QOSA_WLAN_EVT_AP_CONNECT_FAILED,      /*!< A station failed to connect */
    QOSA_WLAN_EVT_AP_STOPPED,             /*!< Soft-AP stopped */
    QOSA_WLAN_EVT_MAX,                    /*!< Boundary value, not a valid event */
} qosa_wlan_evt_e;

/**
 * @enum qosa_wlan_country_policy_e
 * @brief Country code policy
 */
typedef enum
{
    QOSA_WLAN_COUNTRY_POLICY_AUTO = 0,  /*!< Country code selected automatically */
    QOSA_WLAN_COUNTRY_POLICY_MANUAL,    /*!< Country code specified manually */
} qosa_wlan_country_policy_e;

/**
 * @struct qosa_wlan_mfp_cfg_t
 * @brief Management frame protection (802.11w) configuration
 *
 */
typedef struct
{
    qosa_bool_t mfpr; /*!< Whether management frame protection is required */
    qosa_bool_t mfpc; /*!< Whether management frame protection capability is enabled */
} qosa_wlan_mfp_cfg_t;

/**
 * @struct qosa_wlan_eap_cert_cfg_t
 * @brief EAP certificate configuration
 *
 */
typedef struct
{
    char *cert; /*!< Pointer to the certificate content */
} qosa_wlan_eap_cert_cfg_t;

/**
 * @struct qosa_wlan_eap_cfg_t
 * @brief EAP enterprise network configuration, used by qosa_wlan_start_with_eap()
 */
typedef struct
{
    char eap_ver;                                   /*!< EAP version */
    qosa_wlan_eap_type_e eap_type;                  /*!< EAP type */
    qosa_wlan_peap_type_e peap_type;                /*!< PEAP sub-type */
    qosa_wlan_eap_cert_cfg_t cert;                  /*!< Certificate configuration */
    char identity[QOSA_WLAN_IDENTITY_MAX_LEN];      /*!< Authentication identity */
    char password[QOSA_WLAN_WPA2_PASSWORD_MAX_LEN]; /*!< Authentication password */
} qosa_wlan_eap_cfg_t;

/**
 * @struct qosa_wlan_country_t
 * @brief Country and channel configuration
 *
 */
typedef struct
{
    char cc[3];                        /*!< Two country-code bytes plus an environment byte; not necessarily NUL-terminated */
    qosa_uint8_t schan;                /*!< First available channel number */
    qosa_uint8_t nchan;                /*!< Number of available channels */
    qosa_int8_t max_tx_power;          /*!< Maximum TX power */
    qosa_wlan_country_policy_e policy; /*!< Country code policy */
} qosa_wlan_country_t;

/**
 * @struct qosa_wlan_ipv4_config_t
 * @brief IPv4 configuration
 *
 * @note Use NUL-terminated dotted-decimal address strings.
 */
typedef struct
{
    qosa_wlan_address_type_e addr_type;       /*!< How the address is obtained */
    char address[QOSA_WLAN_IPV4_ADDR_LEN];    /*!< Local IP address */
    char gateway[QOSA_WLAN_IPV4_ADDR_LEN];    /*!< Gateway address */
    char netmask[QOSA_WLAN_IPV4_ADDR_LEN];    /*!< Subnet mask */
    char dns1[QOSA_WLAN_IPV4_ADDR_LEN];       /*!< Primary DNS server */
    char dns2[QOSA_WLAN_IPV4_ADDR_LEN];       /*!< Secondary DNS server */
} qosa_wlan_ipv4_config_t;

/**
 * @struct qosa_wlan_dns_server_t
 * @brief One DNS server entry
 *
 */
typedef struct
{
    char address[QOSA_WLAN_DNS_ADDR_LEN]; /*!< NUL-terminated IP address; an empty string means unconfigured */
} qosa_wlan_dns_server_t;

/**
 * @struct qosa_wlan_event_msg_t
 * @brief Event message passed to the registered status callback
 *
 * @note Valid only during the callback.
 */
typedef struct
{
    qosa_wlan_evt_e event; /*!< Event type */
    void *data;            /*!< Event payload, or QOSA_NULL when no payload is provided */
} qosa_wlan_event_msg_t;

/**
 * @struct qosa_wlan_ipv6_config_t
 * @brief IPv6 address configuration
 *
 */
typedef struct
{
    qosa_uint32_t address[4]; /*!< 128-bit address */
    qosa_uint8_t addr_type;   /*!< Address type */
    qosa_uint8_t addr_state;  /*!< Address state */
} qosa_wlan_ipv6_config_t;

/**
 * @struct qosa_wlan_ip_config_t
 * @brief IPv4 and IPv6 configuration set
 *
 */
typedef struct
{
    qosa_wlan_ipv6_config_t ipv6[QOSA_WLAN_MAX_IPV6_ADDRESSES]; /*!< IPv6 address list */
    qosa_size_t ipv6_count;                                     /*!< Number of valid IPv6 addresses */
    qosa_wlan_ipv4_config_t ipv4;                               /*!< IPv4 configuration */
} qosa_wlan_ip_config_t;

/**
 * @struct qosa_wlan_sta_config_t
 * @brief Station configuration
 *
 * @note Keep dhcp_enabled consistent with ip.ipv4.addr_type;
 *       NUL-terminate SSID and password within their buffers.
 */
typedef struct
{
    qosa_bool_t dhcp_enabled;              /*!< Whether DHCP is requested */
    char ssid[QOSA_WLAN_SSID_MAX_LEN + 1]; /*!< Target SSID, NUL-terminated, at most 32 bytes excluding NUL */
    char pwd[QOSA_WLAN_PWD_MAX_LEN + 1];   /*!< Target password, NUL-terminated, at most 64 bytes excluding NUL; empty for an open network */
    char bssid[QOSA_WLAN_BSSID_SIZE + 1];  /*!< Target AP MAC in binary form, all zero means not specified */
    qosa_wlan_mfp_cfg_t mfp_cfg;           /*!< Management frame protection configuration */
    qosa_wlan_ip_config_t ip;              /*!< Station IP configuration */
} qosa_wlan_sta_config_t;

/**
 * @struct qosa_wlan_uap_config_t
 * @brief Soft-AP configuration
 *
 * @note NUL-terminate both SSID and password within their buffers.
 */
typedef struct
{
    char ssid[QOSA_WLAN_SSID_MAX_LEN]; /*!< SSID of the soft-AP, at most 32 bytes excluding NUL */
    char pwd[QOSA_WLAN_PWD_MAX_LEN];   /*!< Password of the soft-AP, at most 63 bytes excluding NUL */
    qosa_uint16_t security;            /*!< Security type, mandatory, see qosa_wlan_security_type_e */
    qosa_uint16_t channel;             /*!< Channel number, 0 means auto channel selection */
    qosa_uint16_t acs_band;            /*!< Auto channel selection band */
    qosa_wlan_mfp_cfg_t mfp_cfg;       /*!< Management frame protection configuration */
    qosa_wlan_ip_config_t ip;          /*!< IP configuration of the soft-AP */
} qosa_wlan_uap_config_t;

/**
 * @struct qosa_wlan_network_t
 * @brief Network start configuration passed to qosa_wlan_start()
 *
 * @note STA/APSTA requires sta_cfg; AP/APSTA requires uap_cfg.
 */
typedef struct
{
    qosa_wlan_mode_e mode;                    /*!< Working mode */
    qosa_wlan_sta_config_t *sta_cfg;          /*!< Station configuration, may be QOSA_NULL outside STA/APSTA */
    qosa_wlan_uap_config_t *uap_cfg;          /*!< Soft-AP configuration, may be QOSA_NULL outside AP/APSTA */
} qosa_wlan_network_t;

/**
 * @struct qosa_wlan_link_status_t
 * @brief Station link status
 *
 */
typedef struct
{
    char ssid[QOSA_WLAN_SSID_MAX_LEN];        /*!< SSID of the connected AP, NUL-terminated */
    char bssid[QOSA_WLAN_BSSID_SIZE];         /*!< MAC of the connected AP in binary form, not a string */
    qosa_int16_t rssi;                        /*!< Signal strength, unit dBm */
    qosa_uint16_t channel;                    /*!< Current channel */
    qosa_uint16_t security;                   /*!< Security type, see qosa_wlan_security_type_e */
} qosa_wlan_link_status_t;

/**
 * @struct qosa_wlan_ip_status_t
 * @brief IP status of an interface
 *
 * @note Field availability and MAC representation depend on the platform;
 *       unsupported fields are not measured values.
 */
typedef struct
{
    qosa_uint8_t dhcp;                                          /*!< IPv4 address mode, see qosa_wlan_address_type_e */
    char ip[QOSA_WLAN_IPV4_ADDR_LEN];                           /*!< Local IP address */
    char gw[QOSA_WLAN_IPV4_ADDR_LEN];                           /*!< Gateway address */
    char netmask[QOSA_WLAN_IPV4_ADDR_LEN];                      /*!< Subnet mask */
    char dns1[QOSA_WLAN_IPV4_ADDR_LEN];                         /*!< Primary DNS server */
    char dns2[QOSA_WLAN_IPV4_ADDR_LEN];                         /*!< Secondary DNS server */
    char mac[QOSA_WLAN_MAC_STR_MAX_LEN];                        /*!< Interface MAC address, representation depends on the platform */
    char broadcastip[QOSA_WLAN_IPV4_ADDR_LEN];                  /*!< Broadcast address */
    qosa_wlan_ipv6_config_t ipv6[QOSA_WLAN_MAX_IPV6_ADDRESSES]; /*!< IPv6 addresses */
    qosa_size_t ipv6_count;                                     /*!< Number of IPv6 addresses */
} qosa_wlan_ip_status_t;

/**
 * @brief WLAN status event callback type, registered by qosa_wlan_register_status_cb()
 *
 * @param[in] param
 *          - Pointer to a qosa_wlan_event_msg_t, cast is required by the callee
 *          - The message and its data are valid only during the callback, copy the
 *            content if it must be kept after returning
 *
 * @note Callbacks may run before an API returns. Keep them non-blocking;
 *       defer network-control operations to an application task.
 */
typedef void (*qosa_wlan_event_cb)(void *param);

/**
 * @brief Initialize the WLAN driver
 *
 * @note Initialize WLAN before starting network operations.
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_driver_init(void);

/**
 * @brief Deinitialize the WLAN driver and release the radio resources
 *
 * @note Stop active interfaces with qosa_wlan_stop() first.
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_driver_deinit(void);

/**
 * @brief Set the country code
 *
 * @param[in] country
 *          - Country code buffer of exactly three octets, including its environment byte
 *            (the environment byte may be NUL), for example "CN"
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_set_country_code(const char *country);

/**
 * @brief Get the current country code
 *
 * @param[out] country
 *          - Output buffer of at least three octets
 *          - Exactly three bytes are copied; no additional NUL is appended.
 *            The environment byte may already be NUL. To use the result as a
 *            string, provide four bytes and terminate the fourth byte yourself
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_get_country_code(char *country);

/**
 * @brief Get the complete country and channel configuration
 *
 * @param[out] ct
 *          - Country configuration, see qosa_wlan_country_t
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_get_country(qosa_wlan_country_t *ct);

/**
 * @brief Get the current working channel
 *
 * @param[out] channel
 *          - Channel number currently in use
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_get_channel(qosa_uint16_t *channel);

/**
 * @brief Set the MAC address
 *
 * @param[in] mac
 *          - MAC address of six bytes
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_set_mac(const qosa_uint8_t *mac);

/**
 * @brief Get the MAC address of the station interface
 *
 * @param[out] mac
 *          - Output buffer of six bytes
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_get_mac(qosa_uint8_t *mac);

/**
 * @brief Start the WiFi in the mode given by network->mode, STA and soft-AP
 *        start together or separately according to the mode
 *
 * @param[in] network
 *          - Network configuration, see qosa_wlan_network_t
 *
 * @note Observe QOSA_WLAN_EVT_STA_GOT_IP or QOSA_WLAN_EVT_AP_STARTED for readiness;
 *       callbacks may occur before this function returns.
 * @note Call from task context. Startup failure may leave partial state changes.
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: startup accepted, not necessarily connected
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_start(const qosa_wlan_network_t *network);

/**
 * @brief Start the station with EAP enterprise authentication
 *
 * @param[in] network
 *          - Network configuration
 * @param[in] eap
 *          - EAP authentication configuration, see qosa_wlan_eap_cfg_t
 *
 * @note Observe status callbacks for connection progress.
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: startup accepted, not necessarily connected
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_start_with_eap(const qosa_wlan_network_t *network, qosa_wlan_eap_cfg_t *eap);

/**
 * @brief Stop the WiFi
 *
 * @param[in] mode
 *          - Mode to stop, see qosa_wlan_mode_e. QOSA_WLAN_MODE_APSTA stops both
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_stop(qosa_wlan_mode_e mode);

/**
 * @brief Register the WLAN status event callback
 *
 * @param[in] cb
 *          - Event callback, pass QOSA_NULL to unregister
 *
 * @note Registration failure clears the callback.
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_register_status_cb(qosa_wlan_event_cb cb);

/**
 * @brief Get the station link status
 *
 * @param[out] status
 *          - Link status, see qosa_wlan_link_status_t
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_get_link_status(qosa_wlan_link_status_t *status);

/**
 * @brief Get the IP status of the specified interface
 *
 * @param[out] status
 *          - IP status, see qosa_wlan_ip_status_t
 * @param[in] interface
 *          - Only QOSA_WLAN_MODE_STA and QOSA_WLAN_MODE_AP are valid, APSTA is rejected
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_get_ip_status(qosa_wlan_ip_status_t *status, qosa_wlan_mode_e interface);

/**
 * @brief Query the maximum supported DNS server count
 *
 * @param[out] max_count
 *          - Required set/get array length, not the configured server count;
 *            zero on failure
 *
 * @note Network initialization is not required.
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_get_dns_server_max(qosa_size_t *max_count);

/**
 * @brief Replace the complete DNS server configuration
 *
 * @param[in] servers
 *          - Non-NULL array of count entries with NUL-terminated unicast IP literals;
 *            empty addresses clear entries. IPv4/IPv6 support depends on the platform
 * @param[in] count
 *          - Must equal the value written to *max_count by
 *            qosa_wlan_get_dns_server_max()
 *
 * @note Call from application task context after network initialization.
 *       Address validation failures leave the DNS configuration unchanged.
 *
 * @warning Pass exactly the queried maximum count with a matching array
 *          capacity. Do not rely on platform-side count validation; incorrect
 *          counts may overwrite memory or clear unintended entries.
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_set_dns_server(const qosa_wlan_dns_server_t servers[], qosa_size_t count);

/**
 * @brief Read the complete DNS server configuration
 *
 * @param[out] servers
 *          - Non-NULL array of count entries; receives NUL-terminated IP strings,
 *            or empty strings for unconfigured entries
 * @param[in] count
 *          - Must equal the value written to *max_count by
 *            qosa_wlan_get_dns_server_max()
 *
 * @note Call from application task context after network initialization.
 *
 * @return qosa_wlan_errcode_e
 *       - QOSA_WLAN_SUCCESS: successful
 *       - Other values: failed, see qosa_wlan_errcode_e
 */
qosa_wlan_errcode_e qosa_wlan_get_dns_server(qosa_wlan_dns_server_t servers[], qosa_size_t count);

/**
 * @brief Determine the address family of an IP string
 *
 * @param[in] ip
 *          - IP string to be checked
 *
 * @return qosa_wlan_ip_type_e
 *       - Return QOSA_WLAN_IP_TYPE_V4 for an IPv4 literal
 *       - Return QOSA_WLAN_IP_TYPE_V6 for an IPv6 literal
 *       - Return QOSA_WLAN_IP_TYPE_INVALID for an invalid string or a QOSA_NULL pointer
 */
qosa_wlan_ip_type_e qosa_wlan_check_ip_str_type(const char *ip);

/**
 * @brief Check whether the soft-AP has been started
 *
 * @return qosa_bool_t
 *       - Return QOSA_TRUE if the soft-AP is up
 *       - Return QOSA_FALSE if the soft-AP is down or the underlying query fails
 */
qosa_bool_t qosa_wlan_is_uap_started(void);

/**
 * @brief Check whether the station is associated with an AP
 *
 * @note Association does not imply IP readiness; use qosa_wlan_is_sta_ipv4_connected().
 *
 * @return qosa_bool_t
 *       - Return QOSA_TRUE if the link state is connected or got IP
 *       - Return QOSA_FALSE if not connected or the underlying query fails
 */
qosa_bool_t qosa_wlan_is_sta_connected(void);

/**
 * @brief Check whether the station has obtained an IPv4 address
 *
 * @note IP address readiness does not imply Internet connectivity.
 *
 * @return qosa_bool_t
 *       - Return QOSA_TRUE if the platform reports IPv4 address readiness
 *       - Return QOSA_FALSE if the address is not ready or the query fails
 */
qosa_bool_t qosa_wlan_is_sta_ipv4_connected(void);

/**
 * @brief Check whether the station has obtained an IPv6 address
 *
 * @return qosa_bool_t
 *       - Return QOSA_TRUE if the platform reports IPv6 address readiness
 *       - Return QOSA_FALSE if the address is not ready, the query is unsupported,
 *         or the query fails
 */
qosa_bool_t qosa_wlan_is_sta_ipv6_connected(void);

#ifdef __cplusplus
}
#endif

#endif
