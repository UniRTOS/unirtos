#include "qosa_def.h"
#include "qosa_log.h"
#include "qosa_sys.h"
#include "public/qcm_net.h"

#include <common/bk_include.h>
#include <components/event.h>
#include <components/modem_driver.h>
#include <components/netif.h>
#include <lwip/netifapi.h>
#include <modules/wifi.h>
#include "net.h"


#define QOS_LOG_TAG LOG_TAG_NET_API
#define QCM_NET_WIFI_TIMEOUT_MS 15000U
#define QCM_NET_WIFI_POLL_MS 250U
#define QCM_NET_MONITOR_MS 1000U
#define QCM_NET_WIFI_RETRY_MS 60000U

#define QCM_NET_AP_IP         "192.168.4.1"
#define QCM_NET_AP_MASK       "255.255.255.0"
#define QCM_NET_AP_GATEWAY    "192.168.4.1"
#define QCM_NET_AP_DNS        "192.168.4.1"
#define QCM_NET_AP_EVT_STOPPED 0x01U
#define QCM_NET_AP_EVT_STARTED 0x02U


typedef enum {
    QCM_NET_WIFI_IDLE,
    QCM_NET_WIFI_CONNECTING,
    QCM_NET_WIFI_READY,
} qcm_net_wifi_state_t;

typedef enum {
    QCM_NET_MODEM_STOPPED,
    QCM_NET_MODEM_NO_IP,
    QCM_NET_MODEM_HAS_IP,
} qcm_net_modem_state_t;

static struct {
    qosa_mutex_t           lock;
    qosa_sem_t             wake;
    qosa_task_t            worker;
    //wifi sta item
    bool                   wifi_enable;
    
    qcm_net_wifi_state_t   wifi_state;
    uint32_t               wifi_started_at;
    uint32_t               wifi_last_attempt_at;
    wifi_sta_config_t      wifi_config;
#if CONFIG_WIFI_VNET_CONTROLLER && CONFIG_LWIP
    bool                   sta_netif_removed;
#endif
    //modem item
    bool                   modem_enable;

    qcm_net_modem_state_t  modem_state;
    uint8_t                modem_proto;
    uint8_t                modem_if;

    //wifi ap item
    bool                   ap_started;
    wifi_ap_config_t       ap_config;
    bool                   ap_sta_synced;

    //net common item
    netif_if_t             net_iface;
    char                   net_ip[NETIF_IP4_STR_LEN];
    
    qcm_net_event_cb      event_cb;
    void                 *user_param;
} net_mgr;

static uint8_t qcm_net_ap_follow_sta(void);
static int qcm_net_ap_stop_locked(void);

static int qcm_net_save_wifi(const qcm_net_wifi_config_t *cfg)
{
    wifi_sta_config_t sta = {0};
    qosa_size_t ssid_len = cfg->ssid ? qosa_strlen(cfg->ssid) : 0;
    qosa_size_t password_len = cfg->password ? qosa_strlen(cfg->password) : 0;

    if (ssid_len == 0 || ssid_len >= sizeof(sta.ssid) ||
        password_len >= sizeof(sta.password))
    {
        QLOGE("Invalid Wi-Fi SSID or password length\n");
        return QCM_NET_INVALID_PARAM;
    }

    qosa_memcpy(sta.ssid, cfg->ssid, ssid_len);
    if (cfg->password)
    {
        qosa_memcpy(sta.password, cfg->password, password_len);
    }
    sta.security = cfg->password ? WIFI_SECURITY_AUTO : WIFI_SECURITY_NONE;
    qosa_memcpy(&net_mgr.wifi_config, &sta, sizeof(sta));
    net_mgr.wifi_enable = true;
    return QCM_NET_OK;
}

/* STA and SoftAP share one radio; STA power save can doze it and starve
 * SoftAP clients, so keep it off for hotspot/uplink use. */
static void qcm_net_disable_sta_ps(void)
{
    bk_err_t ret = bk_wifi_sta_pm_disable();

    if (ret != BK_OK)
    {
        QLOGW("Disable STA power save failed: %d\n", ret);
    }
}

static int qcm_net_start_wifi(void)
{
    bk_err_t ret;

    qcm_net_disable_sta_ps();
    net_mgr.wifi_last_attempt_at = rtos_get_time();
    ret = bk_wifi_sta_set_config(&net_mgr.wifi_config);
    if (ret == BK_OK)
    {
#if CONFIG_WIFI_VNET_CONTROLLER && CONFIG_LWIP
        /* The hosted driver removes the STA netif on stop but does not restore it on restart. */
        if (net_mgr.sta_netif_removed)
        {
            uint8_t mac[WIFI_MAC_LEN];
            if (bk_wifi_sta_get_mac(mac) != BK_OK || host_wlan_add_netif(mac) != ERR_OK)
            {
                QLOGE("Could not restore Wi-Fi STA netif\n");
                return QCM_NET_FAIL;
            }
            net_mgr.sta_netif_removed = false;
        }
#endif
        ret = bk_wifi_sta_start();
    }
    if (ret != BK_OK)
    {
        QLOGE("Wi-Fi start failed: %d\n", ret);
        return QCM_NET_FAIL;
    }
    return QCM_NET_IN_PROGRESS;
}

static int qcm_net_stop_wifi(void)
{
    bk_err_t ret = bk_wifi_sta_stop();
    if (ret != BK_OK)
    {
        QLOGE("Wi-Fi stop failed: %d\n", ret);
        return QCM_NET_FAIL;
    }
#if CONFIG_WIFI_VNET_CONTROLLER && CONFIG_LWIP
    net_mgr.sta_netif_removed = true;
#endif
    net_mgr.wifi_state = QCM_NET_WIFI_IDLE;
    return QCM_NET_OK;
}

static bool qcm_net_read_ipv4(netif_if_t iface, char ip[NETIF_IP4_STR_LEN])
{
    netif_ip4_config_t ip4 = {0};

    if (bk_netif_get_ip4_config(iface, &ip4) != BK_OK ||
        ip4.ip[0] == '\0' || qosa_strcmp(ip4.ip, "0.0.0.0") == 0)
    {
        return false;
    }
    if (ip)
    {
        qosa_memcpy(ip, ip4.ip, sizeof(ip4.ip));
    }
    return true;
}

static int qcm_net_select_route(struct netif *iface)
{
    err_t ret = netifapi_netif_set_default(iface);
    if (ret != ERR_OK)
    {
        QLOGE("Could not select the default route: %d\n", ret);
        return QCM_NET_FAIL;
    }
    return QCM_NET_OK;
}

static void qcm_net_restore_modem_route(void)
{
#if CONFIG_LWIP_PPP_SUPPORT
    if (qcm_net_read_ipv4(NETIF_IF_PPP, NULL))
    {
        qcm_net_select_route(net_get_ppp_netif_handle());
        return;
    }
#endif
#if CONFIG_BK_MODEM
    if (qcm_net_read_ipv4(NETIF_IF_MODEM, NULL))
    {
        qcm_net_select_route(net_get_modem_handle());
    }
#endif
}

static struct netif *qcm_net_uplink_netif(void)
{
    if (net_mgr.wifi_state == QCM_NET_WIFI_READY)
    {
        return net_get_sta_handle();
    }
    if (net_mgr.modem_state == QCM_NET_MODEM_STOPPED)
    {
        return NULL;
    }
#if CONFIG_LWIP_PPP_SUPPORT
    if (qcm_net_read_ipv4(NETIF_IF_PPP, NULL))
    {
        return net_get_ppp_netif_handle();
    }
#endif
#if CONFIG_BK_MODEM
    if (qcm_net_read_ipv4(NETIF_IF_MODEM, NULL))
    {
        return net_get_modem_handle();
    }
#endif
    return NULL;
}

/* The SDK makes the AP netif the default route when the AP gets its address,
 * which stops NAPT forwarding AP clients to the uplink. Keep the uplink default. */
static void qcm_net_keep_uplink_route(void)
{
    struct netif *uplink = qcm_net_uplink_netif();

    if (uplink && netif_default != uplink)
    {
        qcm_net_select_route(uplink);
    }
}

static void qcm_net_save_modem(const qcm_net_modem_config_t *cfg)
{
    net_mgr.modem_proto = cfg->comm_proto;
    net_mgr.modem_if = cfg->comm_if;
    net_mgr.modem_enable = true;
}

static bool qcm_net_modem_has_ipv4(void)
{
    return qcm_net_read_ipv4(NETIF_IF_PPP, NULL) ||
           qcm_net_read_ipv4(NETIF_IF_MODEM, NULL);
}

static int qcm_net_stop_modem(void)
{
    bk_err_t ret = bk_modem_deinit();

    if (ret != BK_OK)
    {
        QLOGE("Modem stop failed: %d\n", ret);
        return QCM_NET_FAIL;
    }
    net_mgr.modem_state = QCM_NET_MODEM_STOPPED;
    return QCM_NET_OK;
}

static int qcm_net_start_modem(void)
{
    bk_err_t ret;

    if (net_mgr.modem_state != QCM_NET_MODEM_STOPPED)
    {
        if (qcm_net_modem_has_ipv4())
        {
            net_mgr.modem_state = QCM_NET_MODEM_HAS_IP;
            return QCM_NET_OK;
        }
        return QCM_NET_IN_PROGRESS;
    }

    ret = bk_modem_init(net_mgr.modem_proto, net_mgr.modem_if);
    if (ret != BK_OK)
    {
        QLOGE("Modem start failed: %d\n", ret);
        return QCM_NET_FAIL;
    }
    net_mgr.modem_state = QCM_NET_MODEM_NO_IP;
    qosa_sem_release(net_mgr.wake);
    return QCM_NET_IN_PROGRESS;
}

static void qcm_net_check_wifi(char ip[NETIF_IP4_STR_LEN])
{
    wifi_linkstate_reason_t link;
    bool known = bk_wifi_sta_get_linkstate_with_reason(&link) == BK_OK;
    bool ready = known &&
                 (link.state == WIFI_LINKSTATE_STA_CONNECTED ||
                  link.state == WIFI_LINKSTATE_STA_GOT_IP) && qcm_net_read_ipv4(NETIF_IF_STA, ip);
    bool route_failed = ready && net_mgr.wifi_state == QCM_NET_WIFI_CONNECTING &&
                        qcm_net_select_route(net_get_sta_handle()) != QCM_NET_OK;

    if (ready && !route_failed)
    {
        if (net_mgr.wifi_state == QCM_NET_WIFI_CONNECTING)
        {
            if (net_mgr.modem_state != QCM_NET_MODEM_STOPPED)
            {
                qcm_net_stop_modem();
                qcm_net_select_route(net_get_sta_handle());
            }
            net_mgr.wifi_state = QCM_NET_WIFI_READY;
        }
        return;
    }

    if (route_failed ||
        (known && (link.state == WIFI_LINKSTATE_STA_CONNECT_FAILED ||
                   net_mgr.wifi_state == QCM_NET_WIFI_READY)) ||
        (net_mgr.wifi_state == QCM_NET_WIFI_CONNECTING &&
         rtos_get_time() - net_mgr.wifi_started_at >= QCM_NET_WIFI_TIMEOUT_MS))
    {
        QLOGI("Wi-Fi unavailable\n");
        if (qcm_net_stop_wifi() != QCM_NET_OK)
        {
            return;
        }
        if (net_mgr.modem_state != QCM_NET_MODEM_STOPPED)
        {
            qcm_net_restore_modem_route();
        }
        else if (net_mgr.modem_enable)
        {
            qcm_net_start_modem();
        }
    }
}

static bool qcm_net_connected_event(qcm_net_ip_addr_t *addr)
{
    netif_if_t iface = NETIF_IF_INVALID;
    char *ip = addr->ip_addr.ip4.ip;

    if (net_mgr.wifi_state == QCM_NET_WIFI_READY)
    {
        if (ip[0] == '\0')
        {
            return false;
        }
        iface = NETIF_IF_STA;
    }
    else if (net_mgr.modem_state != QCM_NET_MODEM_STOPPED)
    {
        if (qcm_net_read_ipv4(NETIF_IF_PPP, ip))
        {
            iface = NETIF_IF_PPP;
        }
        else if (qcm_net_read_ipv4(NETIF_IF_MODEM, ip))
        {
            iface = NETIF_IF_MODEM;
        }
    }

    if (iface == NETIF_IF_INVALID)
    {
        net_mgr.net_ip[0] = '\0';
        return false;
    }
    if (iface == net_mgr.net_iface && qosa_strcmp(ip, net_mgr.net_ip) == 0)
    {
        return false;
    }

    net_mgr.net_iface = iface;
    qosa_memcpy(net_mgr.net_ip, ip, sizeof(net_mgr.net_ip));
    addr->ip_type = QCM_NET_IP_V4;
    return true;
}

static void qcm_net_worker(void *arg)
{
    (void)arg;

    for (;;)
    {
        uint32_t delay = QOSA_WAIT_FOREVER;
        qcm_net_ip_addr_t addr = {0};
        qcm_net_ip_addr_t ap_addr = {0};
        void *ap_value = NULL;
        uint8_t ap_events = 0;
        qcm_net_event_cb connected_cb = NULL;
        qcm_net_event_cb disconnected_cb = NULL;
        qcm_net_event_cb ap_cb = NULL;

        if (qosa_mutex_lock(net_mgr.lock, QOSA_WAIT_FOREVER) != QOSA_ERROR_OK)
        {
            QLOGE("Could not lock network state\n");
            delay = QCM_NET_WIFI_POLL_MS;
        }
        else if (!net_mgr.wifi_enable && !net_mgr.modem_enable)
        {
            if (net_mgr.ap_started)
            {
                qcm_net_keep_uplink_route();
                delay = QCM_NET_MONITOR_MS;
            }
            qosa_mutex_unlock(net_mgr.lock);
        }
        else
        {
            if (net_mgr.wifi_state != QCM_NET_WIFI_IDLE)
            {
                qcm_net_check_wifi(addr.ip_addr.ip4.ip);
                if (net_mgr.wifi_state != QCM_NET_WIFI_IDLE)
                {
                    delay = net_mgr.wifi_state == QCM_NET_WIFI_READY ?
                            QCM_NET_MONITOR_MS : QCM_NET_WIFI_POLL_MS;
                }
            }
            if (net_mgr.modem_state != QCM_NET_MODEM_STOPPED &&
                qcm_net_modem_has_ipv4())
            {
                net_mgr.modem_state = QCM_NET_MODEM_HAS_IP;
            }
            else if (net_mgr.modem_state == QCM_NET_MODEM_HAS_IP)
            {
                net_mgr.modem_state = QCM_NET_MODEM_NO_IP;
                QLOGI("Modem disconnected\n");
                if (net_mgr.wifi_state != QCM_NET_WIFI_READY)
                {
                    disconnected_cb = net_mgr.event_cb;
                }
                if (net_mgr.wifi_enable && net_mgr.wifi_state == QCM_NET_WIFI_IDLE)
                {
                    if (qcm_net_start_wifi() == QCM_NET_IN_PROGRESS)
                    {
                        net_mgr.wifi_state = QCM_NET_WIFI_CONNECTING;
                        net_mgr.wifi_started_at = rtos_get_time();
                        delay = QCM_NET_WIFI_POLL_MS;
                        QLOGI("Starting Wi-Fi after Modem disconnect\n");
                    }
                    else
                    {
                        QLOGE("Could not start Wi-Fi after Modem disconnect\n");
                    }
                }
            }
            /* Retry Wi-Fi regardless of the Modem state, otherwise a Modem without an
             * IP address (or no Modem at all) leaves the link OFFLINE forever. */
            if (net_mgr.wifi_enable && net_mgr.wifi_state == QCM_NET_WIFI_IDLE)
            {
                uint32_t elapsed = rtos_get_time() - net_mgr.wifi_last_attempt_at;

                if (elapsed >= QCM_NET_WIFI_RETRY_MS)
                {
                    if (qcm_net_start_wifi() == QCM_NET_IN_PROGRESS)
                    {
                        net_mgr.wifi_state = QCM_NET_WIFI_CONNECTING;
                        net_mgr.wifi_started_at = rtos_get_time();
                        delay = QCM_NET_WIFI_POLL_MS;
                        QLOGI("Retrying Wi-Fi, Modem state %d\n", net_mgr.modem_state);
                    }
                    else
                    {
                        QLOGE("Could not retry Wi-Fi, Modem state %d\n", net_mgr.modem_state);
                        if (delay > QCM_NET_WIFI_RETRY_MS)
                        {
                            delay = QCM_NET_WIFI_RETRY_MS;
                        }
                    }
                }
                else if (delay > QCM_NET_WIFI_RETRY_MS - elapsed)
                {
                    delay = QCM_NET_WIFI_RETRY_MS - elapsed;
                }
            }
            if (net_mgr.modem_state != QCM_NET_MODEM_STOPPED &&
                delay == QOSA_WAIT_FOREVER)
            {
                delay = QCM_NET_MONITOR_MS;
            }
            if (net_mgr.ap_started)
            {
                ap_events = qcm_net_ap_follow_sta();
                qcm_net_keep_uplink_route();
                if (delay == QOSA_WAIT_FOREVER)
                {
                    delay = QCM_NET_MONITOR_MS;
                }
            }
            if (ap_events)
            {
                ap_cb = net_mgr.event_cb;
                if ((ap_events & QCM_NET_AP_EVT_STARTED) &&
                    qcm_net_read_ipv4(NETIF_IF_AP, ap_addr.ip_addr.ip4.ip))
                {
                    ap_addr.ip_type = QCM_NET_IP_V4;
                    ap_value = &ap_addr;
                }
            }
            if (net_mgr.event_cb)
            {
                if (qcm_net_connected_event(&addr))
                {
                    connected_cb = net_mgr.event_cb;
                }
            }
            qosa_mutex_unlock(net_mgr.lock);
        }
        if (disconnected_cb)
        {
            disconnected_cb(QCM_NET_HOST_DISCONNECTED, NULL);
        }
        if (connected_cb)
        {
            connected_cb(QCM_NET_HOST_CONNECTED, &addr);
        }
        if (ap_cb && (ap_events & QCM_NET_AP_EVT_STOPPED))
        {
            ap_cb(QCM_NET_HOST_AP_STOPED, NULL);
        }
        if (ap_cb && (ap_events & QCM_NET_AP_EVT_STARTED))
        {
            ap_cb(QCM_NET_HOST_AP_STARTUP, ap_value);
        }
        qosa_sem_wait(net_mgr.wake, delay);
    }
}

/* Runs on the Wi-Fi event task. Does not take net_mgr.lock, because the worker may
 * hold it while calling Wi-Fi APIs that depend on the event task. */
static bk_err_t qcm_net_ap_sta_event(void *arg, event_module_t module, int event_id,
                                     void *event_data)
{
    qcm_net_event_cb cb = net_mgr.event_cb;
    qcm_net_sub_dev_t dev = {0};
    uint8_t event;

    (void)arg;
    (void)module;
    if (event_id == EVENT_WIFI_AP_CONNECTED)
    {
        event = QCM_NET_SUB_DEV_CONNECTED;
    }
    else if (event_id == EVENT_WIFI_AP_DISCONNECTED)
    {
        event = QCM_NET_SUB_DEV_DISCONNECTED;
    }
    else
    {
        return BK_OK;
    }
    /* Both SDK event structs start with the station MAC. */
    if (event_data)
    {
        qosa_memcpy(dev.mac, ((wifi_event_ap_connected_t *)event_data)->mac, QCM_NET_MAC_LEN);
    }
    QLOGI("AP station %s: %02x:%02x:%02x:%02x:%02x:%02x\n",
          event == QCM_NET_SUB_DEV_CONNECTED ? "joined" : "left",
          dev.mac[0], dev.mac[1], dev.mac[2], dev.mac[3], dev.mac[4], dev.mac[5]);
    if (cb)
    {
        cb(event, &dev);
    }
    return BK_OK;
}

void qcm_net_init(qcm_net_event_cb cb, void *user_param)
{
    if (net_mgr.worker)
    {
        if (qosa_mutex_lock(net_mgr.lock, QOSA_WAIT_FOREVER) != QOSA_ERROR_OK)
        {
            QLOGE("Could not lock network state\n");
            return;
        }
        if (net_mgr.event_cb != cb)
        {
            net_mgr.net_ip[0] = '\0';
        }
        net_mgr.event_cb = cb;
        net_mgr.user_param = user_param;
        qosa_mutex_unlock(net_mgr.lock);
        qosa_sem_release(net_mgr.wake);
        return;
    }
    if (qosa_mutex_create(&net_mgr.lock) != QOSA_ERROR_OK)
    {
        QLOGE("Could not initialize network lock\n");
        return;
    }
    if (qosa_sem_create_ex(&net_mgr.wake, 0, 1) != QOSA_ERROR_OK)
    {
        QLOGE("Could not initialize network wake semaphore\n");
        qosa_mutex_delete(net_mgr.lock);
        return;
    }
    net_mgr.event_cb = cb;
    net_mgr.user_param = user_param;
    if (qosa_task_create(&net_mgr.worker, 3072, QOSA_PRIORITY_ABOVE_NORMAL, "qcm_net",
                         qcm_net_worker, NULL) != QOSA_ERROR_OK)
    {
        QLOGE("Could not start network worker\n");
        qosa_sem_delete(net_mgr.wake);
        qosa_mutex_delete(net_mgr.lock);
        return;
    }
    if (bk_event_register_cb(EVENT_MOD_WIFI, EVENT_WIFI_AP_CONNECTED,
                             qcm_net_ap_sta_event, NULL) != BK_OK ||
        bk_event_register_cb(EVENT_MOD_WIFI, EVENT_WIFI_AP_DISCONNECTED,
                             qcm_net_ap_sta_event, NULL) != BK_OK)
    {
        QLOGE("Could not register AP station events\n");
    }
}

static int qcm_net_open_locked(uint8_t mode, const qcm_net_config_t *cfg)
{
    if (!net_mgr.wifi_enable && !net_mgr.modem_enable &&
        (net_mgr.wifi_state != QCM_NET_WIFI_IDLE || net_mgr.modem_state != QCM_NET_MODEM_STOPPED))
    {
        QLOGE("Retry network close before reopening\n");
        return QCM_NET_FAIL;
    }

    if (mode == QCM_NET_BY_WIFI)
    {
        int ret;

        ret = qcm_net_save_wifi(&cfg->sta_cfg);
        if (ret != QCM_NET_OK)
        {
            return ret;
        }
        if (net_mgr.wifi_state != QCM_NET_WIFI_IDLE)
        {
            return net_mgr.wifi_state == QCM_NET_WIFI_READY ? QCM_NET_OK : QCM_NET_IN_PROGRESS;
        }
        ret = qcm_net_start_wifi();
        if (ret == QCM_NET_FAIL && net_mgr.modem_enable &&
            net_mgr.modem_state == QCM_NET_MODEM_STOPPED)
        {
            return qcm_net_start_modem();
        }
        if (ret == QCM_NET_IN_PROGRESS)
        {
            net_mgr.wifi_state = QCM_NET_WIFI_CONNECTING;
            net_mgr.wifi_started_at = rtos_get_time();
            if (qosa_sem_release(net_mgr.wake) != QOSA_ERROR_OK)
            {
                QLOGI("Network worker wake already pending\n");
            }
        }
        return ret;
    }

    if (net_mgr.wifi_state != QCM_NET_WIFI_IDLE)
    {
        qcm_net_save_modem(&cfg->modem_cfg);
        return QCM_NET_OK;
    }

    if (net_mgr.modem_state == QCM_NET_MODEM_STOPPED)
    {
        qcm_net_save_modem(&cfg->modem_cfg);
    }
    return qcm_net_start_modem();
}

int qcm_net_open(uint8_t mode, qcm_net_config_t *cfg)
{
    int ret;

    if (!cfg || (mode != QCM_NET_BY_WIFI && mode != QCM_NET_BY_MODEM))
    {
        QLOGE("Invalid network configuration or mode: %u\n", (unsigned)mode);
        return QCM_NET_INVALID_PARAM;
    }
    if (!net_mgr.worker || qosa_mutex_lock(net_mgr.lock, QOSA_WAIT_FOREVER) != QOSA_ERROR_OK)
    {
        QLOGE("Network manager unavailable\n");
        return QCM_NET_FAIL;
    }

    ret = qcm_net_open_locked(mode, cfg);
    qosa_mutex_unlock(net_mgr.lock);
    return ret;
}

int qcm_net_close(void)
{
    int ret = QCM_NET_OK;

    if (!net_mgr.worker || qosa_mutex_lock(net_mgr.lock, QOSA_WAIT_FOREVER) != QOSA_ERROR_OK)
    {
        QLOGE("Network manager unavailable\n");
        return QCM_NET_FAIL;
    }

    net_mgr.wifi_enable = false;
    net_mgr.modem_enable = false;
    qosa_memset(&net_mgr.wifi_config, 0, sizeof(net_mgr.wifi_config));
    net_mgr.net_iface = NETIF_IF_INVALID;
    net_mgr.net_ip[0] = '\0';

    if (net_mgr.wifi_state != QCM_NET_WIFI_IDLE && qcm_net_stop_wifi() != QCM_NET_OK)
    {
        ret = QCM_NET_FAIL;
    }
    if (net_mgr.modem_state != QCM_NET_MODEM_STOPPED && qcm_net_stop_modem() != QCM_NET_OK)
    {
        ret = QCM_NET_FAIL;
    }
    if (qcm_net_ap_stop_locked() != QCM_NET_OK)
    {
        ret = QCM_NET_FAIL;
    }
    qosa_mutex_unlock(net_mgr.lock);
    return ret;
}

static uint8_t qcm_net_sta_channel(void)
{
    wifi_link_status_t link = {0};

    if (net_mgr.wifi_state != QCM_NET_WIFI_READY ||
        bk_wifi_sta_get_link_status(&link) != BK_OK)
    {
        return 0;
    }
    return link.channel;
}

static void qcm_net_ap_set_channel(wifi_ap_config_t *ap, uint8_t channel)
{
    ap->channel = channel;
    ap->acs = channel == 0 ? 1U : 0U;
}

static int qcm_net_ap_apply_locked(void)
{
    bk_err_t ret;

    qcm_net_disable_sta_ps();
    ret = bk_wifi_ap_set_config(&net_mgr.ap_config);

    if (ret == BK_OK)
    {
        ret = bk_wifi_ap_start();
    }
    if (ret != BK_OK)
    {
        QLOGE("AP start failed: %d\n", ret);
        return QCM_NET_FAIL;
    }
    net_mgr.ap_started = true;
    return QCM_NET_OK;
}

/* STA and AP share one radio, so restart the AP on the STA's channel whenever STA
 * connects or changes channel. Returns QCM_NET_AP_EVT_* flags for events to report
 * after unlocking. */
static uint8_t qcm_net_ap_follow_sta(void)
{
    uint8_t channel = qcm_net_sta_channel();
    bk_err_t ret;

    if (channel == 0)
    {
        net_mgr.ap_sta_synced = false;
        return 0;
    }
    if (!net_mgr.ap_started ||
        (net_mgr.ap_sta_synced && channel == net_mgr.ap_config.channel))
    {
        return 0;
    }
    QLOGI("Restarting AP from channel %u on STA channel %u\n",
          (unsigned)net_mgr.ap_config.channel, (unsigned)channel);
    ret = bk_wifi_ap_stop();
    if (ret != BK_OK)
    {
        QLOGE("AP stop failed: %d\n", ret);
        return 0;
    }
    net_mgr.ap_started = false;
    net_mgr.ap_sta_synced = false;
    qcm_net_ap_set_channel(&net_mgr.ap_config, channel);
    if (qcm_net_ap_apply_locked() != QCM_NET_OK)
    {
        qosa_memset(&net_mgr.ap_config, 0, sizeof(net_mgr.ap_config));
        return QCM_NET_AP_EVT_STOPPED;
    }
    net_mgr.ap_sta_synced = true;
    return QCM_NET_AP_EVT_STOPPED | QCM_NET_AP_EVT_STARTED;
}

static int qcm_net_ap_start_locked(const char *ap_ssid, const char *ap_pwd)
{
    wifi_ap_config_t ap = WIFI_DEFAULT_AP_CONFIG();
    netif_ip4_config_t ap_ip4 = {0};
    qosa_size_t ssid_len = ap_ssid ? qosa_strlen(ap_ssid) : 0;
    qosa_size_t pwd_len = ap_pwd ? qosa_strlen(ap_pwd) : 0;
    bk_err_t ret;

    if (ssid_len == 0 || ssid_len >= sizeof(ap.ssid) ||
        (pwd_len != 0 && (pwd_len < 8 || pwd_len >= sizeof(ap.password))))
    {
        QLOGE("Invalid AP SSID or password length\n");
        return QCM_NET_INVALID_PARAM;
    }

    if (net_mgr.ap_started)
    {
        QLOGE("AP already started\n");
        return QCM_NET_FAIL;
    }
    qosa_strcpy(ap_ip4.ip, QCM_NET_AP_IP);
    qosa_strcpy(ap_ip4.mask, QCM_NET_AP_MASK);
    qosa_strcpy(ap_ip4.gateway, QCM_NET_AP_GATEWAY);
    qosa_strcpy(ap_ip4.dns, QCM_NET_AP_DNS);

    ret = bk_netif_set_ip4_config(NETIF_IF_AP, &ap_ip4);
    if (ret != BK_OK)
    {
        QLOGE("configure AP IP failed: %d\n", ret);
    }

    qosa_memset(ap.ssid, 0, sizeof(ap.ssid));
    qosa_memset(ap.password, 0, sizeof(ap.password));
    qosa_memcpy(ap.ssid, ap_ssid, ssid_len);
    if (pwd_len)
    {
        qosa_memcpy(ap.password, ap_pwd, pwd_len);
    }
    ap.security = pwd_len ? WIFI_SECURITY_WPA2_AES : WIFI_SECURITY_NONE;
    ap.max_con = 8;
    qcm_net_ap_set_channel(&ap, qcm_net_sta_channel());
    qosa_memcpy(&net_mgr.ap_config, &ap, sizeof(ap));

    if (qcm_net_ap_apply_locked() != QCM_NET_OK)
    {
        return QCM_NET_FAIL;
    }
    /* Started on the current STA channel, so this STA connection needs no restart. */
    net_mgr.ap_sta_synced = ap.channel != 0;
    QLOGI("AP started: %s, channel %u\n", ap.ssid, (unsigned)ap.channel);
    return QCM_NET_OK;
}

int qcm_net_ap_start(char *ap_ssid, char *ap_pwd)
{
    qcm_net_ip_addr_t addr = {0};
    qcm_net_event_cb cb = NULL;
    void *value = NULL;
    int ret;

    if (!net_mgr.worker || qosa_mutex_lock(net_mgr.lock, QOSA_WAIT_FOREVER) != QOSA_ERROR_OK)
    {
        QLOGE("Network manager unavailable\n");
        return QCM_NET_FAIL;
    }

    ret = qcm_net_ap_start_locked(ap_ssid, ap_pwd);
    if (ret == QCM_NET_OK)
    {
        qcm_net_keep_uplink_route();
        cb = net_mgr.event_cb;
        if (qcm_net_read_ipv4(NETIF_IF_AP, addr.ip_addr.ip4.ip))
        {
            addr.ip_type = QCM_NET_IP_V4;
            value = &addr;
        }
    }
    qosa_mutex_unlock(net_mgr.lock);

    if (ret == QCM_NET_OK)
    {
        qosa_sem_release(net_mgr.wake);
    }
    if (cb)
    {
        cb(QCM_NET_HOST_AP_STARTUP, value);
    }
    return ret;
}

static int qcm_net_ap_stop_locked(void)
{
    bk_err_t ret;

    if (!net_mgr.ap_started)
    {
        return QCM_NET_OK;
    }
    ret = bk_wifi_ap_stop();
    if (ret != BK_OK)
    {
        QLOGE("AP stop failed: %d\n", ret);
        return QCM_NET_FAIL;
    }
    net_mgr.ap_started = false;
    net_mgr.ap_sta_synced = false;
    qosa_memset(&net_mgr.ap_config, 0, sizeof(net_mgr.ap_config));
    QLOGI("AP stopped\n");
    return QCM_NET_OK;
}

int  qcm_net_ap_stop()
{
    int ret;

    if (!net_mgr.worker || qosa_mutex_lock(net_mgr.lock, QOSA_WAIT_FOREVER) != QOSA_ERROR_OK)
    {
        QLOGE("Network manager unavailable\n");
        return QCM_NET_FAIL;
    }
    ret = qcm_net_ap_stop_locked();
    qosa_mutex_unlock(net_mgr.lock);
    return ret;
}