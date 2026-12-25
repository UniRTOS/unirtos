/**
 * @file ql_wlan.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2024-03-27
 * 
 * @copyright Copyright (c) 2024
 * 
 */

#ifndef __QL_WLAN_H
#define __QL_WLAN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "ql_wlan_def.h"

/**************************************************************************************************
* API function
**************************************************************************************************/
/**
 * @brief set country code
 * @param  ct
 * @return int
 */
ql_ret_t ql_wlan_set_country(ql_wifi_country_e ct);

/**
 * @brief get country code
 * @param  ct
 * @return int
 */
ql_ret_t ql_wlan_get_country(ql_wifi_country_t *ct);

int ql_wlan_start_register_cb(void (*cb)(int));
/**
 * @brief start wifi connect 
 *
 * @param network_init_para
 * @return ql_ret_t
 */
ql_ret_t ql_wlan_start(ql_network_init_s *network_init_para);
/**
 * @brief 
 * 
 * @param mode 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_stop(ql_wifi_mode_e mode);
/**
 * @brief start wifi scan
 * 
 * @param ssid 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_start_scan(void);
/**
 * @brief scan callback
 * 
 * @param ind_cb 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_scan_ap_reg_cb(ql_event_cb_t ind_cb);
/**
 * @brief 
 * 
 * @param results 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_sta_scan_result(ql_scan_result_s *results);
/**
 * @brief 
 * 
 * @param ssid_ary 
 * @param ssid_num 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_start_assign_scan(uint8_t **ssid_ary, uint8_t ssid_num);
/**
 * @brief station connect register callback
 * 
 * @param evt_mod 
 * @param cb 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_status_register_cb(ql_system_event_cb_t cb);
/**
 * @brief 
 * 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_start_monitor(uint32_t filter_mask, uint8_t channel);
/**
 * @brief 
 * 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_stop_monitor(void);
/**
 * @brief 
 * 
 * @param fn 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_register_monitor_cb(ql_monitor_cb_t fn);
/**
 * @brief 
 * 
 * @param ap_info 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_ap_para_info_get(ql_network_init_ap_s *ap_info);
/**
 * @brief get ip information
 * 
 * @param outNetpara 
 * @param inInterface 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_get_ip_status(ql_ip_status_s *outnetpara, ql_wifi_mode_e interface);

/**
 * @brief  get connect station 
 * 
 * @param outStatus 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_get_link_status(ql_link_status_s *outstatus);
/**
 * @brief 
 * 
 * @return int 
 */
int ql_wlan_get_channel(void);

/**
 * @brief This interface can only be invoked after the AP is enabled, and generally, it takes 1 second for the system to take effect
 * 
 * @param channel 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_set_channel(int channel);
/**
 * @brief wlan ota update
 * 
 * @param uri 
 * @return int 
 */
ql_ret_t ql_wlan_ota_download(const char *uri);

/**
 * @brief Enter the low-power keepalive mode
 * 
 * @param uri 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_pm_enable(void);  //TODO: set pm type
/**
 * @brief check ap is start
 * 
 * @return uint32_t 
 */
bool ql_ap_ip_is_start(void);

/**
 * @brief check station is start
 * 
 * @return uint32_t 
 */
bool ql_sta_ip_is_start(void);

/**
 * @brief Get station ip info
 * 
 * @param v4_addr
 * @param v6_addr 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_get_sta_ip(ql_ip_addr_t  *v4_addr, ql_ip_addr_t *v6_addr);

/**
 * @brief Get ap ip info
 * 
 * @param v4_addr
 * @param v6_addr 
 * @return ql_ret_t 
 */
ql_ret_t ql_wlan_get_ap_ip(ql_ip_addr_t  *v4_addr, ql_ip_addr_t *v6_addr);


#ifdef __cplusplus
}
#endif

#endif
