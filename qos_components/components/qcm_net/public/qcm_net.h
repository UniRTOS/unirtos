#ifndef QCM_NET_H
#define QCM_NET_H

#include <stdint.h>

#define QCM_NET_OK             0
#define QCM_NET_FAIL           -1
#define QCM_NET_INVALID_PARAM  -2
#define QCM_NET_IN_PROGRESS    -3
#define QCM_NET_BUSY           -4 




#define QCM_NET_BY_WIFI     1
#define QCM_NET_BY_MODEM    2

#define QCM_NET_MODEM_PPP          1
#define QCM_NET_MODEM_USB_IF       1 //current, not support
#define QCM_NET_MODEM_UART_IF      2

typedef struct{
    char   *ssid;
    char   *password;
    uint8_t dhcp_enable; //current, this value isn't used.
    struct{
        char   *ip;
        char   *gateway;
        char   *dns[2];
    }static_ip; // current, this value isn't used.     
}qcm_net_wifi_config_t;

typedef struct{
    char     *apn;     //current, this value isn't used.
    uint8_t  pdp_cid;  //current, this value isn't used.
    uint8_t  comm_proto;
    uint8_t  comm_if;
}qcm_net_modem_config_t;

typedef union{
    qcm_net_wifi_config_t sta_cfg;
    qcm_net_modem_config_t modem_cfg;
}qcm_net_config_t;

#define QCM_NET_IP_V4 4

typedef struct{
    uint8_t    ip_type;
    union{
        struct{
            char ip[16];      
        }ip4;
        struct{
            char ip[40];
            uint8_t addr_idx;
        }ip6;
    }ip_addr;
}qcm_net_ip_addr_t;


typedef enum{
    QCM_NET_HOST_CONNECTED        = 1,
    QCM_NET_HOST_DISCONNECTED     = 2,
    QCM_NET_HOST_AP_STARTUP       = 3,
    QCM_NET_HOST_AP_STOPED        = 4,
    QCM_NET_SUB_DEV_CONNECTED     = 5,
    QCM_NET_SUB_DEV_DISCONNECTED  = 6,
}qcm_net_event_type;

#define QCM_NET_MAC_LEN 6

typedef struct{
    uint8_t mac[QCM_NET_MAC_LEN];
}qcm_net_sub_dev_t;

/* QCM_NET_HOST_CONNECTED supplies a qcm_net_ip_addr_t with ip_type QCM_NET_IP_V4.
 * QCM_NET_HOST_DISCONNECTED and QCM_NET_HOST_AP_STOPED supply NULL.
 * QCM_NET_HOST_AP_STARTUP supplies the AP qcm_net_ip_addr_t, or NULL if the AP
 * address is not yet available. When the AP is restarted to follow the STA
 * channel, AP_STOPED and then AP_STARTUP are reported on the network worker.
 * QCM_NET_SUB_DEV_CONNECTED/DISCONNECTED supply a qcm_net_sub_dev_t with the MAC
 * of the station joining/leaving the AP, and run on the Wi-Fi event task.
 * Host connection events run on the network worker; AP startup from
 * qcm_net_ap_start() runs on its caller. Copy the value to retain it after return. */
typedef void(*qcm_net_event_cb)(uint8_t  event, void *value);

void qcm_net_init(qcm_net_event_cb cb, void *user_param);

/* Call from an application task after qcm_net_init().
 * Wi-Fi credentials are copied and retained. Wi-Fi takes over from Modem only
 * after acquiring IPv4; if Modem loses IPv4, saved Wi-Fi is started automatically.
 * Wi-Fi is retried every 60 seconds while Modem is connected. A Modem config
 * received while Wi-Fi is active or connecting is saved for Wi-Fi failure,
 * timeout or link loss. Pass sta_cfg for QCM_NET_BY_WIFI or modem_cfg for
 * QCM_NET_BY_MODEM. Returns IN_PROGRESS for a pending connection, or OK for
 * an open connection or a saved Modem candidate. Repeated requests for the
 * active type do not restart it. */
int  qcm_net_open(uint8_t mode, qcm_net_config_t *cfg);

/* Call after qcm_net_init(). Stops managed Wi-Fi STA and Modem connections
 * (including pending connections), stops the Wi-Fi AP if it is running, and
 * discards saved candidates. The manager remains initialized. If a stop fails,
 * retry close before reopening. */
int  qcm_net_close(void);

/* Call after qcm_net_init(). Starts the Wi-Fi AP; a NULL or empty ap_pwd opens an
 * unsecured AP, otherwise it must contain at least 8 characters (WPA2). Fails if the
 * AP is already started. Reports QCM_NET_HOST_AP_STARTUP on success.
 * The AP uses the connected STA's channel. Whenever the STA (re)connects or changes
 * channel, the AP is restarted on the STA channel (AP clients briefly disconnect),
 * reporting QCM_NET_HOST_AP_STOPED and then QCM_NET_HOST_AP_STARTUP.
 * AP clients reach the Internet through NAPT over the active uplink (Wi-Fi STA,
 * else Modem), which is kept as the default route while the AP runs. */
int  qcm_net_ap_start(char *ap_ssid, char *ap_pwd);

/* Call after qcm_net_init(). Stops the Wi-Fi AP; succeeds if it is not running. */
int  qcm_net_ap_stop();


#endif//QCM_NET_H