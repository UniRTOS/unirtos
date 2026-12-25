#include "ql_wlan.h"
#include "ql_assert.h"
#include "ql_os.h"
#include "bk_wifi.h"
#include "bk_wifi_types.h"
#include <modules/wifi.h>
#include <modules/wifi_types.h>
#include <components/netif_types.h>
#include <components/netif.h>
#include <components/event.h>
#include <modules/ota.h>
#include "lwip/inet.h"
#include "lwip/ip_addr.h"
#include "lwip/netif.h"
#include "net.h"
#include "mem.h"

#define QL_WLAN_LOG     os_printf

#define QL_WLAN_SEND_EVENT(event)                                       \
do{                                                                     \
    if(g_wlan_event_msg_ref && QL_SYSTEM_EVENT_MAX != event.event_id ){ \
        ql_os_queue_release(g_wlan_event_msg_ref, (uint8_t *)&event, QL_NO_WAIT);  \
    }                                                                   \
}while(0)

#define QL_WLAN_SEND_EVENT_WITH_NULL_MSG(id)                        \
do{                                                                 \
    ql_system_event_t event = { .event_id = id };                   \
    QL_WLAN_SEND_EVENT(event);                                      \
}while(0)

#define INIT_SCAN_DONE_SEMA()                                                                   \
do{                                                                                             \
    int ret = ql_os_semaphore_create(&g_wlan_scan_done_sema_ref, 1, 0);                         \
    if (ret != 0) {                                                                             \
        os_printf(QL_PRINT_ERROR(QL_WIFI_EXECUTE_ERR, (g_wlan_scan_done_sema create failed!))); \
        if (g_wlan_scan_done_sema_ref) {                                                        \
            ql_os_semaphore_delete(g_wlan_scan_done_sema_ref);                                  \
            g_wlan_scan_done_sema_ref = NULL;                                                   \
        }                                                                                       \
        return QL_WIFI_EXECUTE_ERR;                                                             \
    }                                                                                           \
}while(0)

#define QL_WLAN_STA_CONNECTED_SSID   \
                g_wlan_sta_connected_ssid

#define QL_WLAN_STA_CONNECTED_BSSID  \
                g_wlan_sta_connected_bssid

static ql_system_event_cb_t g_wlan_user_event_cb = NULL;
static ql_event_cb_t g_wlan_user_scan_done_cb = NULL;
static uint8_t g_wlan_sta_connected_ssid[QL_WIFI_SSID_MAX_LEN] = { 0 };
static uint8_t g_wlan_sta_connected_bssid[6] = { 0 };
static ql_queue_t g_wlan_event_msg_ref = NULL;
static ql_task_t g_wlan_event_task_ref = NULL;
static ql_sem_t g_wlan_scan_done_sema_ref = NULL;

static void wlan_event_task(void* args) {
    while (1) {
        ql_system_event_t recv_msg = { 0 };
        ql_os_queue_wait(g_wlan_event_msg_ref, (uint8_t*) &recv_msg, QL_WAIT_FOREVER);
        if (NULL != g_wlan_user_event_cb) {
            g_wlan_user_event_cb(NULL, &recv_msg);
        }
    }
}

static int wifi_event_cb(void* arg, int event_module, int event_id, void* event_data) {
    wifi_linkstate_reason_t t_reason;
    ql_system_event_t event = { .event_id = QL_SYSTEM_EVENT_MAX };
    bk_wifi_sta_get_linkstate_with_reason(&t_reason);
    QL_WLAN_LOG("event", "s:%d,r:%d", t_reason.state, t_reason.reason_code);
    switch (event_id) {
        case EVENT_WIFI_AP_CONNECTED:   /* STA CONNECTED MODULE WIFI */
            {
                wifi_event_ap_connected_t* ap_connected = (wifi_event_ap_connected_t*) event_data;
                QL_WLAN_LOG(BK_MAC_FORMAT" connected to AP\n", BK_MAC_STR(ap_connected->mac));
                event.event_id = QL_SYSTEM_EVENT_AP_STACONNECTED;
                memcpy(event.event_info.sta_connected.mac, ap_connected->mac, WIFI_MAC_LEN);
                event.event_info.sta_connected.aid = 0;   /* NOT SUPPORT */
#if defined(LWIP_IPV4_ONLY)
                memset(&event.event_info.sta_connected.ip_info, 0x0, sizeof(event.event_info.sta_connected.ip_info));/* NOT SUPPORT */
#elif defined(LWIP_IPV4_V6_ON)
                memset(&event.event_info.sta_connected.ip_info, 0x0, sizeof(event.event_info.sta_connected.ip_info));/* NOT SUPPORT */
#endif
                break;
            }
        case EVENT_WIFI_AP_DISCONNECTED:
            {
                wifi_event_ap_disconnected_t* ap_disconnected = (wifi_event_ap_disconnected_t*) event_data;
                QL_WLAN_LOG(BK_MAC_FORMAT" disconnected from AP\n", BK_MAC_STR(ap_disconnected->mac));
                event.event_id = QL_SYSTEM_EVENT_AP_STADISCONNECTED;
                memcpy(event.event_info.sta_disconnected.mac, ap_disconnected->mac, WIFI_MAC_LEN);
                event.event_info.sta_connected.aid = 0;   /* NOT SUPPORT */
#if defined(LWIP_IPV4_ONLY)
                memset(&event.event_info.sta_connected.ip_info, 0x0, sizeof(event.event_info.sta_connected.ip_info));/* NOT SUPPORT */
#elif defined(LWIP_IPV4_V6_ON)
                memset(&event.event_info.sta_connected.ip_info, 0x0, sizeof(event.event_info.sta_connected.ip_info));/* NOT SUPPORT */
#endif
                break;
            }
        case EVENT_WIFI_STA_CONNECTED:
            {
                wifi_event_sta_connected_t* sta_connected = (wifi_event_sta_connected_t*) event_data;
                QL_WLAN_LOG("STA connected to %s\n", sta_connected->ssid);
                event.event_id = QL_SYSTEM_EVENT_STA_CONNECTED;
                memcpy(event.event_info.connected.ssid, sta_connected->ssid, MIN(sizeof(event.event_info.connected.ssid), sizeof(sta_connected->ssid)));
                event.event_info.connected.ssid_len = strlen((char*) event.event_info.connected.ssid);
                memcpy(event.event_info.connected.bssid, sta_connected->bssid, WIFI_BSSID_LEN);
                event.event_info.connected.channel = bk_wifi_get_channel();
                event.event_info.connected.authmode = 0;  /* NOT SUPPORT */
                memcpy(QL_WLAN_STA_CONNECTED_SSID, event.event_info.connected.ssid, sizeof(event.event_info.connected.ssid));
                memcpy(QL_WLAN_STA_CONNECTED_BSSID, event.event_info.connected.bssid, WIFI_BSSID_LEN);
                break;
            }
        case EVENT_WIFI_STA_DISCONNECTED:
            {
                wifi_event_sta_disconnected_t* sta_disconnected = (wifi_event_sta_disconnected_t*) event_data;
                QL_WLAN_LOG("STA disconnected, reason(%d)\n", sta_disconnected->disconnect_reason);
                event.event_id = QL_SYSTEM_EVENT_STA_DISCONNECTED;
                memcpy(event.event_info.disconnected.ssid, QL_WLAN_STA_CONNECTED_SSID, sizeof(event.event_info.disconnected.ssid));
                event.event_info.disconnected.ssid_len = strlen((char*) event.event_info.disconnected.ssid);
                memcpy(event.event_info.disconnected.bssid, QL_WLAN_STA_CONNECTED_BSSID, WIFI_BSSID_LEN);
                event.event_info.disconnected.reason = sta_disconnected->disconnect_reason;
                memset(QL_WLAN_STA_CONNECTED_SSID, 0x0, sizeof(QL_WLAN_STA_CONNECTED_SSID));
                memset(QL_WLAN_STA_CONNECTED_BSSID, 0x0, sizeof(QL_WLAN_STA_CONNECTED_BSSID));
                break;
            }
        default:
            QL_WLAN_LOG("rx event <%d %d>\n", event_module, event_id);
            return BK_OK;
    }
    QL_WLAN_SEND_EVENT(event);
    return BK_OK;
}

static int wifi_netif_event_cb(void* arg, int event_module, int event_id, void* event_data) {
    ql_system_event_t event = { .event_id = QL_SYSTEM_EVENT_MAX };
    switch (event_id) {
        case EVENT_NETIF_GOT_IP4:
            {
                netif_event_got_ip4_t* got_ip = (netif_event_got_ip4_t*) event_data;
                QL_WLAN_LOG("%s got ip\n", got_ip->netif_if == NETIF_IF_STA ? "STA" : "unknown netif");
                netif_ip4_config_t t_ip4 = { 0 };
                bk_netif_get_ip4_config(got_ip->netif_if, &t_ip4);
                event.event_id = QL_SYSTEM_EVENT_STA_GOT_IP;
#if defined(LWIP_IPV4_ONLY)
                event.event_info.got_ip.ip_info.ip.addr = inet_addr(t_ip4.ip);
                event.event_info.got_ip.ip_info.netmask.addr = inet_addr(t_ip4.mask);
                event.event_info.got_ip.ip_info.gw.addr = inet_addr(t_ip4.gateway);
                event.event_info.got_ip.ip_info.dns1.addr = inet_addr(t_ip4.dns);
                event.event_info.got_ip.ip_info.dns2.addr = 0;
#elif defined(LWIP_IPV4_V6_ON)
                event.event_info.got_ip.ip_info.ip.u_addr.ip4.addr = inet_addr(t_ip4.ip);
                event.event_info.got_ip.ip_info.netmask.u_addr.ip4.addr = inet_addr(t_ip4.mask);
                event.event_info.got_ip.ip_info.gw.u_addr.ip4.addr = inet_addr(t_ip4.gateway);
                event.event_info.got_ip.ip_info.dns1.u_addr.ip4.addr = inet_addr(t_ip4.dns);
                event.event_info.got_ip.ip_info.dns2.u_addr.ip4.addr = 0;
#endif
                break;
            }
        default:
            QL_WLAN_LOG("rx event <%d %d>\n", event_module, event_id);
            return BK_OK;
    }
    QL_WLAN_SEND_EVENT(event);
    return BK_OK;
}

static int wifi_scan_cb(void* arg, int event_module, int event_id, void* event_data) {
    if (g_wlan_scan_done_sema_ref) {
        ql_os_semaphore_release(g_wlan_scan_done_sema_ref);
    }
    if (g_wlan_user_scan_done_cb) {
        g_wlan_user_scan_done_cb(NULL, 0, QL_SYSTEM_EVENT_SCAN_DONE, NULL);
    }
    return BK_OK;
}

/**
 * @brief set country code
 * @param  ct
 * @return int
 */
ql_ret_t ql_wlan_set_country(ql_wifi_country_e ct) {
    wifi_country_t cty = { 0 };
    switch (ct) {
        case CN:
            // strcpy(cty.cc,"CN");
            cty.cc[0] = 'C';
            cty.cc[1] = 'N';
            cty.cc[2] = '\0';
            cty.schan = 1;
            cty.nchan = 13;
            cty.max_tx_power = 0;
            cty.policy = WIFI_COUNTRY_POLICY_AUTO;
            break;
        case JP:
            // strcpy(cty.cc,"JP");
            cty.cc[0] = 'J';
            cty.cc[1] = 'P';
            cty.cc[2] = '\0';
            cty.schan = 1;
            cty.nchan = 14;
            cty.max_tx_power = 0;
            cty.policy = WIFI_COUNTRY_POLICY_AUTO;
            break;
        case USA:
            cty.cc[0] = 'U';
            cty.cc[1] = 'S';
            cty.cc[2] = 'A';
            cty.schan = 1;
            cty.nchan = 11;
            cty.max_tx_power = 0;
            cty.policy = WIFI_COUNTRY_POLICY_AUTO;
            break;
        default:
            os_printf(QL_PRINT_ERROR(QL_WIFI_INVALID_PARAM_ERR, (code = % d)), ct);
            return QL_WIFI_INVALID_PARAM_ERR;
    }
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_set_country(&cty), BK_OK, QL_WIFI_EXECUTE_ERR);
    return QL_WIFI_SUCCESS;
}

/**
 * @brief get country code
 * @param  ct
 * @return int
 */
ql_ret_t ql_wlan_get_country(ql_wifi_country_t* ct) {
    QL_RETURN_IF_NULL(ct, QL_WIFI_INVALID_PARAM_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_get_country((wifi_country_t*) ct), BK_OK, QL_WIFI_EXECUTE_ERR);
    return QL_WIFI_SUCCESS;
}

static void (*ql_wlan_start_cb)(int wifi_mode);
int ql_wlan_start_register_cb(void (*cb)(int))
{
    if (ql_wlan_start_cb != cb)
    {
        ql_wlan_start_cb = cb;
    }

    return 0;
}
/**
 * @brief start wifi connect
 *
 * @param network_init_para
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_start(ql_network_init_s* network_init_para) {
    QL_RETURN_IF_NULL(network_init_para, QL_WIFI_INVALID_PARAM_ERR);
    QL_WLAN_LOG("mode:%d\r\n", network_init_para->wifi_mode);
    switch (network_init_para->wifi_mode) {
        case QL_SOFT_AP:
            {
                wifi_ap_config_t ap_config = WIFI_DEFAULT_AP_CONFIG();
                netif_ip4_config_t ip4_config = { 0 };
                strncpy(ip4_config.ip, network_init_para->local_ip_addr, NETIF_IP4_STR_LEN);
                strncpy(ip4_config.mask, network_init_para->net_mask, NETIF_IP4_STR_LEN);
                strncpy(ip4_config.gateway, network_init_para->gateway_ip_addr, NETIF_IP4_STR_LEN);
                strncpy(ip4_config.dns, network_init_para->dns_server_ip_addr, NETIF_IP4_STR_LEN);
                QL_RETURN_IF_FUNC_EXEC_ERR(bk_netif_set_ip4_config(NETIF_IF_AP, &ip4_config), BK_OK, QL_WIFI_EXECUTE_ERR);
                strncpy((char*) ap_config.ssid, network_init_para->wifi_ssid, WIFI_SSID_STR_LEN);
                strncpy(ap_config.password, network_init_para->wifi_key, WIFI_PASSWORD_LEN);
                QL_WLAN_LOG("ssid:%s  key:%s\r\n", ap_config.ssid, ap_config.password);
                ap_config.max_con = network_init_para->max_connect;
                QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_ap_set_config(&ap_config), BK_OK, QL_WIFI_EXECUTE_ERR);
                QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_ap_start(), BK_OK, QL_WIFI_EXECUTE_ERR);
                QL_WLAN_SEND_EVENT_WITH_NULL_MSG(QL_SYSTEM_EVENT_AP_START);
                break;
            }
        case QL_STATION:
            {
                wifi_sta_config_t sta_config = WIFI_DEFAULT_STA_CONFIG();
                strncpy((char*) sta_config.ssid, network_init_para->wifi_ssid, WIFI_SSID_STR_LEN);
                strncpy(sta_config.password, network_init_para->wifi_key, WIFI_PASSWORD_LEN);
                strncpy((char*) sta_config.bssid, network_init_para->wifi_bssid, WIFI_BSSID_LEN);
                QL_WLAN_LOG("ssid:%s password:%s\n", sta_config.ssid, sta_config.password);
                QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_sta_set_config(&sta_config), BK_OK, QL_WIFI_EXECUTE_ERR);
                if (network_init_para->dhcp_mode) {
                    QL_RETURN_IF_FUNC_EXEC_ERR(bk_netif_dhcpc_start(NETIF_IF_STA), BK_OK, QL_WIFI_EXECUTE_ERR);
                }
                QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_sta_start(), BK_OK, QL_WIFI_EXECUTE_ERR);
                QL_WLAN_SEND_EVENT_WITH_NULL_MSG(QL_SYSTEM_EVENT_STA_START);
                break;
            }
        default:
            os_printf(QL_PRINT_ERROR(QL_WIFI_INVALID_PARAM_ERR, (mode = % d)), network_init_para->wifi_mode);
            return QL_WIFI_INVALID_PARAM_ERR;
    }

	if (ql_wlan_start_cb != NULL){
		ql_wlan_start_cb((int)network_init_para->wifi_mode);
	}

    return QL_WIFI_SUCCESS;
}
/**
 * @brief
 *
 * @param mode
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_stop(ql_wifi_mode_e mode) {
    switch (mode) {
        case QL_SOFT_AP:
            QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_ap_stop(), BK_OK, QL_WIFI_EXECUTE_ERR);
            QL_WLAN_SEND_EVENT_WITH_NULL_MSG(QL_SYSTEM_EVENT_AP_STOP);
            break;
        case QL_STATION:
            QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_sta_stop(), BK_OK, QL_WIFI_EXECUTE_ERR);
            QL_WLAN_SEND_EVENT_WITH_NULL_MSG(QL_SYSTEM_EVENT_STA_STOP);
            break;
        default:
            os_printf(QL_PRINT_ERROR(QL_WIFI_INVALID_PARAM_ERR, (mode = % d)), mode);
            return QL_WIFI_INVALID_PARAM_ERR;
    }
    return QL_WIFI_SUCCESS;
}
/**
 * @brief start wifi scan
 *
 * @param ssid
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_start_scan(void) {
    if (NULL == g_wlan_scan_done_sema_ref) {
        INIT_SCAN_DONE_SEMA();
    }
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_scan_start(NULL), BK_OK, QL_WIFI_EXECUTE_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_event_register_cb(EVENT_MOD_WIFI, EVENT_WIFI_SCAN_DONE, (event_cb_t) wifi_scan_cb, NULL), BK_OK, QL_WIFI_EXECUTE_ERR);
    return QL_WIFI_SUCCESS;
}
/**
 * @brief scan callback
 *
 * @param ind_cb
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_scan_ap_reg_cb(ql_event_cb_t ind_cb) {
    g_wlan_user_scan_done_cb = ind_cb;
    return QL_WIFI_SUCCESS;
}
/**
 * @brief
 *
 * @param results
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_sta_scan_result(ql_scan_result_s* results) {
    QL_RETURN_IF_NULL(results, QL_WIFI_INVALID_PARAM_ERR);
    memset(results, 0x0, sizeof(ql_scan_result_s));
    if (g_wlan_scan_done_sema_ref) {
        // 10后超时
        if (QL_RET_OK != ql_os_semaphore_wait(g_wlan_scan_done_sema_ref, 10000)) {
            os_printf(QL_PRINT_ERROR(QL_WIFI_EXECUTE_ERR, (wait scan done timeout!)));
            return QL_WIFI_EXECUTE_ERR;
        }
    }
    else {
        os_printf(QL_PRINT_ERROR(QL_WIFI_EXECUTE_ERR, (g_wlan_scan_done_sema_ref == NULL!)));
        return QL_WIFI_EXECUTE_ERR;
    }
    wifi_scan_result_t scan_result = {0};
    bk_err_t ret = bk_wifi_scan_get_result(&scan_result);
    if (ret != BK_OK) {
        return QL_WIFI_EXECUTE_ERR;
    }

    results->apnum = (char)scan_result.ap_num;
    if (scan_result.ap_num > 0 && scan_result.aps != NULL) {
        results->ql_aplist_s = (ql_apliststruct *)os_malloc(sizeof(ql_apliststruct) * scan_result.ap_num);
        if (results->ql_aplist_s == NULL) {
            bk_wifi_scan_free_result(&scan_result);
            return QL_WIFI_EXECUTE_ERR;
        }
        memset(results->ql_aplist_s, 0, sizeof(ql_apliststruct) * scan_result.ap_num);
        for (int i = 0; i < scan_result.ap_num; i++) {
            wifi_scan_ap_info_t *ap = &scan_result.aps[i];
            strncpy(results->ql_aplist_s[i].ssid, ap->ssid, sizeof(results->ql_aplist_s[i].ssid) - 1);
            results->ql_aplist_s[i].appower = (char)ap->rssi;
            memcpy(results->ql_aplist_s[i].bssid, ap->bssid, sizeof(results->ql_aplist_s[i].bssid));
            results->ql_aplist_s[i].channel = (char)ap->channel;
            results->ql_aplist_s[i].security = (uint8_t)ap->security;
        }
    }

    bk_wifi_scan_free_result(&scan_result);
    return QL_WIFI_SUCCESS;
}
/**
 * @brief
 *
 * @param ssid_ary
 * @param ssid_num
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_start_assign_scan(uint8_t** ssid_ary, uint8_t ssid_num) {
    (void) ssid_num;
    QL_RETURN_IF_NULL(ssid_ary, QL_WIFI_INVALID_PARAM_ERR);
    QL_RETURN_IF_NULL(*ssid_ary,QL_WIFI_INVALID_PARAM_ERR);
    wifi_scan_config_t p_config = { 0 };
    if (NULL == g_wlan_scan_done_sema_ref) {
        INIT_SCAN_DONE_SEMA();
    }
    strcpy(p_config.ssid, (const char*) *ssid_ary);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_scan_start(&p_config), BK_OK, QL_WIFI_EXECUTE_ERR);
    bk_event_register_cb(EVENT_MOD_WIFI, EVENT_WIFI_SCAN_DONE, (event_cb_t) wifi_scan_cb, NULL);
    return QL_WIFI_SUCCESS;
}
/**
 * @brief station connect register callback
 *
 * @param evt_mod
 * @param cb
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_status_register_cb(ql_system_event_cb_t cb) {
    int ret = 0;
    if (cb) {
        if (NULL == g_wlan_event_msg_ref) {
            ret = ql_os_queue_create(&g_wlan_event_msg_ref, sizeof(ql_system_event_t), 32);
            if (QL_RET_OK != ret) {
                os_printf(QL_PRINT_ERROR(QL_WIFI_EXECUTE_ERR, (wlan_event_msg_queue create failed!remaining heap : % d)), xPortGetFreeHeapSize());
                if (NULL != g_wlan_event_msg_ref) {
                    ql_os_queue_delete(g_wlan_event_msg_ref);
                    g_wlan_event_msg_ref = NULL;
                }
                return QL_WIFI_EXECUTE_ERR;
            }
        }
        if (NULL == g_wlan_event_task_ref) {
            ret = ql_os_task_create(&g_wlan_event_task_ref, 2048, RTOS_HIGHER_PRIORTIY_THAN(5), "wlan_event_task", wlan_event_task, NULL);
            if (QL_RET_OK != ret) {
                os_printf(QL_PRINT_ERROR(QL_WIFI_EXECUTE_ERR, (wlan_event_task create failed!remaining heap : % d)), xPortGetFreeHeapSize());
                if (NULL != g_wlan_event_msg_ref) {
                    ql_os_queue_delete(g_wlan_event_msg_ref);
                    g_wlan_event_msg_ref = NULL;
                }
                if (NULL != g_wlan_event_task_ref) {
                    ql_os_task_delete(g_wlan_event_task_ref);
                    g_wlan_event_task_ref = NULL;
                }
                return QL_WIFI_EXECUTE_ERR;
            }
        }
        QL_RETURN_IF_FUNC_EXEC_ERR(
            bk_event_register_cb(EVENT_MOD_WIFI, EVENT_WIFI_AP_CONNECTED, (event_cb_t) wifi_event_cb, NULL),
            BK_OK, QL_WIFI_EXECUTE_ERR
        );
        QL_RETURN_IF_FUNC_EXEC_ERR(
            bk_event_register_cb(EVENT_MOD_WIFI, EVENT_WIFI_AP_DISCONNECTED, (event_cb_t) wifi_event_cb, NULL),
            BK_OK, QL_WIFI_EXECUTE_ERR
        );
        QL_RETURN_IF_FUNC_EXEC_ERR(
            bk_event_register_cb(EVENT_MOD_WIFI, EVENT_WIFI_STA_CONNECTED, (event_cb_t) wifi_event_cb, NULL),
            BK_OK, QL_WIFI_EXECUTE_ERR
        );
        QL_RETURN_IF_FUNC_EXEC_ERR(
            bk_event_register_cb(EVENT_MOD_WIFI, EVENT_WIFI_STA_DISCONNECTED, (event_cb_t) wifi_event_cb, NULL),
            BK_OK, QL_WIFI_EXECUTE_ERR
        );
        QL_RETURN_IF_FUNC_EXEC_ERR(
            bk_event_register_cb(EVENT_MOD_NETIF, EVENT_ID_ALL, (event_cb_t) wifi_netif_event_cb, NULL),
            BK_OK, QL_WIFI_EXECUTE_ERR
        );
    }
    else {
        QL_RETURN_IF_FUNC_EXEC_ERR(
            bk_event_unregister_cb(EVENT_MOD_WIFI, EVENT_WIFI_AP_CONNECTED, (event_cb_t) wifi_event_cb),
            BK_OK, QL_WIFI_EXECUTE_ERR
        );
        QL_RETURN_IF_FUNC_EXEC_ERR(
            bk_event_unregister_cb(EVENT_MOD_WIFI, EVENT_WIFI_AP_DISCONNECTED, (event_cb_t) wifi_event_cb),
            BK_OK, QL_WIFI_EXECUTE_ERR
        );
        QL_RETURN_IF_FUNC_EXEC_ERR(
            bk_event_unregister_cb(EVENT_MOD_WIFI, EVENT_WIFI_STA_CONNECTED, (event_cb_t) wifi_event_cb),
            BK_OK, QL_WIFI_EXECUTE_ERR
        );
        QL_RETURN_IF_FUNC_EXEC_ERR(
            bk_event_unregister_cb(EVENT_MOD_WIFI, EVENT_WIFI_STA_DISCONNECTED, (event_cb_t) wifi_event_cb),
            BK_OK, QL_WIFI_EXECUTE_ERR
        );
        QL_RETURN_IF_FUNC_EXEC_ERR(
            bk_event_unregister_cb(EVENT_MOD_NETIF, EVENT_ID_ALL, (event_cb_t) wifi_netif_event_cb),
            BK_OK, QL_WIFI_EXECUTE_ERR
        );
        if (NULL != g_wlan_event_msg_ref) {
            ql_os_queue_delete(g_wlan_event_msg_ref);
            g_wlan_event_msg_ref = NULL;
        }
        if (NULL != g_wlan_event_task_ref) {
            ql_os_task_delete(g_wlan_event_task_ref);
            g_wlan_event_task_ref = NULL;
        }
    }
    g_wlan_user_event_cb = cb;
    return QL_WIFI_SUCCESS;
}
/**
 * @brief
 *
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_start_monitor(uint32_t filter_mask, uint8_t channel) {
    (void) filter_mask;
    (void) channel;
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_monitor_start(), BK_OK, QL_WIFI_EXECUTE_ERR);
    return QL_WIFI_SUCCESS;
}
/**
 * @brief
 *
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_stop_monitor(void) {
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_monitor_stop(), BK_OK, QL_WIFI_EXECUTE_ERR);
    return QL_WIFI_SUCCESS;
}
/**
 * @brief
 *
 * @param fn
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_register_monitor_cb(ql_monitor_cb_t fn) {
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_monitor_register_cb((wifi_monitor_cb_t) fn), BK_OK, QL_WIFI_EXECUTE_ERR);
    return QL_WIFI_SUCCESS;
}
/**
 * @brief
 *
 * @param ap_info
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_ap_para_info_get(ql_network_init_ap_s* ap_info) {
    QL_RETURN_IF_NULL(ap_info, QL_WIFI_INVALID_PARAM_ERR);
    netif_ip4_config_t t_ip4 = { 0 };
    if (uap_ip_is_start()) {
        wifi_ap_config_t ap_config = { 0 };
        QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_ap_get_config(&ap_config), BK_OK, QL_WIFI_EXECUTE_ERR);
        memcpy(ap_info->wifi_ssid, ap_config.ssid, MIN(sizeof(ap_info->wifi_ssid), sizeof(ap_config.ssid)));
        memcpy(ap_info->wifi_key, ap_config.password, MIN(sizeof(ap_info->wifi_key), sizeof(ap_config.password)));
        ap_info->channel = ap_config.channel;
        ap_info->security = ap_config.security;
        ap_info->ssid_hidden = ap_config.hidden;
        ap_info->max_con = ap_config.max_con;
        QL_RETURN_IF_FUNC_EXEC_ERR(bk_netif_get_ip4_config(NETIF_IF_AP, &t_ip4), BK_OK, QL_WIFI_EXECUTE_ERR);
        strncpy(ap_info->local_ip_addr, t_ip4.ip, NETIF_IP4_STR_LEN);
        strncpy(ap_info->net_mask, t_ip4.mask, NETIF_IP4_STR_LEN);
        strncpy(ap_info->gateway_ip_addr, t_ip4.gateway, NETIF_IP4_STR_LEN);
        strncpy(ap_info->dns_server_ip_addr, t_ip4.dns, NETIF_IP4_STR_LEN);
        ap_info->dhcp_mode = 0;
        ap_info->wifi_retry_interval = 0;
    }
    else {
        os_printf(QL_PRINT_ERROR(QL_WIFI_EXECUTE_ERR, (AP IS NOT OPEN!)));
        return QL_WIFI_EXECUTE_ERR;
    }
    return QL_WIFI_SUCCESS;
}
/**
 * @brief get ip information
 *
 * @param outNetpara
 * @param inInterface
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_get_ip_status(ql_ip_status_s* outnetpara, ql_wifi_mode_e interface) {
    QL_RETURN_IF_NULL(outnetpara, QL_WIFI_INVALID_PARAM_ERR);
    uint8_t mac[WIFI_MAC_LEN] = { 0 };
    netif_ip4_config_t t_ip4 = { 0 };
    netif_if_t t_netif = NETIF_IF_STA;
    memset(outnetpara, 0x0, sizeof(ql_ip_status_s));
    switch (interface) {
        case QL_SOFT_AP:
            t_netif = NETIF_IF_AP;
            QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_ap_get_mac(mac), BK_OK, QL_WIFI_EXECUTE_ERR);
            break;
        case QL_STATION:
            t_netif = NETIF_IF_STA;
            QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_sta_get_mac(mac), BK_OK, QL_WIFI_EXECUTE_ERR);
            break;
        default:
            os_printf(QL_PRINT_ERROR(QL_WIFI_INVALID_PARAM_ERR, (interface = % d)), interface);
            return QL_WIFI_INVALID_PARAM_ERR;
    }
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_netif_get_ip4_config(t_netif, &t_ip4), BK_OK, QL_WIFI_EXECUTE_ERR);
    strncpy(outnetpara->ip, t_ip4.ip, NETIF_IP4_STR_LEN);
    strncpy(outnetpara->mask, t_ip4.mask, NETIF_IP4_STR_LEN);
    strncpy(outnetpara->gate, t_ip4.gateway, NETIF_IP4_STR_LEN);
    strncpy(outnetpara->dns, t_ip4.dns, NETIF_IP4_STR_LEN);
    sprintf(outnetpara->mac, "%2X%2X%2X%2X%2X%2X", BK_MAC_STR(mac));
    sprintf(outnetpara->broadcastip, "255.255.255.255");
    return QL_WIFI_SUCCESS;
}
/**
 * @brief  get connect station
 *
 * @param outStatus
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_get_link_status(ql_link_status_s* outstatus) {
    QL_RETURN_IF_NULL(outstatus, QL_WIFI_INVALID_PARAM_ERR);
    wifi_link_status_t link_status = { 0 };
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_sta_get_link_status(&link_status), BK_OK, QL_WIFI_EXECUTE_ERR);
    memset(outstatus, 0x0, sizeof(ql_link_status_s));
    switch (link_status.state) {
        case WIFI_LINKSTATE_STA_IDLE:
        case WIFI_LINKSTATE_STA_CONNECTING:
        case WIFI_LINKSTATE_STA_DISCONNECTED:
        case WIFI_LINKSTATE_STA_CONNECT_FAILED:
            outstatus->conn_state = 0;
            break;
        case WIFI_LINKSTATE_STA_CONNECTED:
        case WIFI_LINKSTATE_STA_GOT_IP:
            outstatus->conn_state = 1;
            break;
        default:
            // do nothing
            break;
    }
    outstatus->wifi_strength = link_status.rssi;
    memcpy(outstatus->ssid, link_status.ssid, MIN(sizeof(outstatus->ssid), sizeof(link_status.ssid)));
    memcpy(outstatus->bssid, link_status.bssid, WIFI_BSSID_LEN);
    outstatus->channel = link_status.channel;
    outstatus->security = link_status.security;
    return QL_WIFI_SUCCESS;
}
/**
 * @brief
 *
 * @return int
 */
int ql_wlan_get_channel(void) {
    return bk_wifi_get_channel();
}

/**
 * @brief
 *
 * @param channel
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_set_channel(int channel) {
    if (true != uap_ip_is_start()) {
        os_printf(QL_PRINT_ERROR(QL_WIFI_EXECUTE_ERR, (AP IS NOT OPEN!)));
        return QL_WIFI_EXECUTE_ERR;
    }
    bk_wifi_set_ap_channel(channel);
    return QL_WIFI_SUCCESS;
}
/**
 * @brief wlan ota update
 *
 * @param uri
 * @return int
 */
ql_ret_t ql_wlan_ota_download(const char* uri) {
    QL_RETURN_IF_NULL(uri, QL_WIFI_INVALID_PARAM_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_http_ota_download(uri), BK_OK, QL_WIFI_EXECUTE_ERR);
    return QL_WIFI_SUCCESS;
}

/**
 * @brief Enter the low-power keepalive mode
 *
 * @param uri
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_pm_enable(void) {
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wifi_sta_pm_enable(), BK_OK, QL_WIFI_EXECUTE_ERR);
    return QL_WIFI_SUCCESS;
}
/**
 * @brief check ap is start
 *
 * @return uint32_t
 */
bool ql_ap_ip_is_start(void) {
    return uap_ip_is_start() == true ? true : false;
}

/**
 * @brief check station is start
 *
 * @return uint32_t
 */
bool ql_sta_ip_is_start(void) {
    return sta_ip_is_start() == true ? true : false;
}

/**
 * @brief Get station ip info
 * 
 * @param v4_addr
 * @param v6_addr 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_get_sta_ip(ql_ip_addr_t* v4_addr, ql_ip_addr_t* v6_addr) {
    QL_RETURN_IF_NULL(v4_addr, QL_WIFI_INVALID_PARAM_ERR);
    QL_RETURN_IF_NULL(v6_addr, QL_WIFI_INVALID_PARAM_ERR);
    ql_ip_status_s outnetpara = { 0 };
    memset(v4_addr, 0x0, sizeof(ql_ip_addr_t));
    memset(v6_addr, 0x0, sizeof(ql_ip_addr_t));
    QL_RETURN_IF_FUNC_EXEC_ERR(ql_wlan_get_ip_status(&outnetpara, QL_STATION), BK_OK, QL_WIFI_EXECUTE_ERR);
#if defined(LWIP_IPV4_ONLY)
    v4_addr->addr = inet_addr(outnetpara.ip);
#elif defined(LWIP_IPV4_V6_ON)
    /* IP4 */
    v4_addr->type = IPADDR_TYPE_V4;
    v4_addr->u_addr.ip4.addr = inet_addr(outnetpara.ip);
    /* IP6 */
    v6_addr->type = IPADDR_TYPE_V6;
    struct netif* netif = net_get_sta_handle();
    memcpy((uint8_t*) v6_addr->u_addr.ip6.addr, (uint8_t*) ip_2_ip6(&netif->ip6_addr[0])->addr, 16);
    uint8_t* ipv6_addr = (uint8_t*) v6_addr->u_addr.ip6.addr;
    QL_WLAN_LOG("ipv6_addr %02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x\r\n",
        ipv6_addr[0], ipv6_addr[1], ipv6_addr[2], ipv6_addr[3],
        ipv6_addr[4], ipv6_addr[5], ipv6_addr[6], ipv6_addr[7],
        ipv6_addr[8], ipv6_addr[9], ipv6_addr[10], ipv6_addr[11],
        ipv6_addr[12], ipv6_addr[13], ipv6_addr[14], ipv6_addr[15]);
    QL_WLAN_LOG("ipv6_state 0x%x\r\n", netif->ip6_addr_state[0]);
#endif
    return QL_WIFI_SUCCESS;
}

/**
 * @brief Get ap ip info
 * 
 * @param v4_addr
 * @param v6_addr 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_get_ap_ip(ql_ip_addr_t* v4_addr, ql_ip_addr_t* v6_addr) {
    QL_RETURN_IF_NULL(v4_addr, QL_WIFI_INVALID_PARAM_ERR);
    QL_RETURN_IF_NULL(v6_addr, QL_WIFI_INVALID_PARAM_ERR);
    ql_ip_status_s outnetpara = { 0 };
    memset(v4_addr, 0x0, sizeof(ql_ip_addr_t));
    memset(v6_addr, 0x0, sizeof(ql_ip_addr_t));
    QL_RETURN_IF_FUNC_EXEC_ERR(ql_wlan_get_ip_status(&outnetpara, QL_SOFT_AP), BK_OK, QL_WIFI_EXECUTE_ERR);
#if defined(LWIP_IPV4_ONLY)
    v4_addr->addr = inet_addr(outnetpara.ip);
#elif defined(LWIP_IPV4_V6_ON)
    /* IP4 */
    v4_addr->type = IPADDR_TYPE_V4;
    v4_addr->u_addr.ip4.addr = inet_addr(outnetpara.ip);
    /* IP6 */
    v6_addr->type = IPADDR_TYPE_V6;
    struct netif* netif = net_get_uap_handle();
    memcpy((uint8_t*) v6_addr->u_addr.ip6.addr, (uint8_t*) ip_2_ip6(&netif->ip6_addr[0])->addr, 16);
    uint8_t* ipv6_addr = (uint8_t*) v6_addr->u_addr.ip6.addr;
    QL_WLAN_LOG("ipv6_addr %02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x\r\n",
        ipv6_addr[0], ipv6_addr[1], ipv6_addr[2], ipv6_addr[3],
        ipv6_addr[4], ipv6_addr[5], ipv6_addr[6], ipv6_addr[7],
        ipv6_addr[8], ipv6_addr[9], ipv6_addr[10], ipv6_addr[11],
        ipv6_addr[12], ipv6_addr[13], ipv6_addr[14], ipv6_addr[15]);
    QL_WLAN_LOG("ipv6_state 0x%x\r\n", netif->ip6_addr_state[0]);
#endif
    return QL_WIFI_SUCCESS;
}
