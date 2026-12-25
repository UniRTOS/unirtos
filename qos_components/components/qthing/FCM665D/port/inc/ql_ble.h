/**
 * @file ql_ble_def.h
 * @author Zhang Yuan (yuan.zhang@quectel.com)
 * @brief 
 * @version 0.1
 * @date 2024-08-13
 * 
 * Copyright (c) 2024, Quectel Wireless Solutions Co., Ltd. All rights reserved. Quectel Wireless Solutions Proprietary and Confidential.
 * 
 */

 #ifndef __QL_BLE_H__
 #define __QL_BLE_H__
 
 
 
 /**************************************************************************************************
 * include
 **************************************************************************************************/
 #include "ql_ble_def.h"
 #include <components/bluetooth/bk_ble.h>
 #include "components/bluetooth/bk_dm_gatts.h"
 #include <components/bluetooth/bk_dm_bluetooth.h>
 #include <components/bluetooth/bk_dm_gap_ble.h>
 #include <components/bluetooth/bk_dm_gatt_common.h>
 #include "components/bluetooth/bk_dm_gattc.h"
 
 //#if 0
 /**************************************************************************************************
 * Function: ql_ble_address_get
 *
 * Description:
 *	This function is used to obtain the MAC address of BLE.
 * 
 * Parameters:
 *	mac_addr				[out]		BLE MAC address
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_address_get(uint8_t *mac_addr);   
 /**************************************************************************************************
 * Function: ql_ble_init
 * Description:
 *	This function is used to  BLE init.
 * 
 * Parameters: none
 *
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_init(void);
 /**************************************************************************************************
 * Function: ql_ble_deinit
 *
 * Description:
 *	This function is used to  BLE deinit.
 *
 * Parameters: none
 *
 *
 * Return:
 *	result code
 *
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_deinit(void);
 /**************************************************************************************************
 * Function: ql_ble_set_notice_cb
 *
 * Description:
 *	This function is used to register the BLE event callback function.
 * 
 * Parameters:
 *	callback				[in]		BLE event callback function
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_set_notice_cb(ql_ble_notice_cb callback);
 
 /**************************************************************************************************
 * Function: ql_ble_set_adv_param
 *
 * Description:
 *	This function is used to set broadcast parameters.
 * 
 * Parameters:
 *	adv_param				[in]		Broadcast parameters
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_set_adv_param(ql_ble_adv_param_t adv_param);
 
 /**************************************************************************************************
 * Function: ql_ble_set_adv_data
 *
 * Description:
 *	This function is used to set broadcast data.
 * 
 * Parameters:
 *	adv_buff				[in]		Broadcast data 
 *	adv_len				    [in]		Broadcast data length
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_set_adv_data(uint8_t *adv_buff, uint16_t adv_len);
 
 /**************************************************************************************************
 * Function: ql_ble_set_scan_rsp_data
 *
 * Description:
 *	This function is used to set the scan response data.
 * 
 * Parameters:
 *	scan_rsp				[in]		Scan response data 
 *	scan_rsp_len			[in]		Scan response data length
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_set_scan_rsp_data(uint8_t *scan_rsp, uint16_t scan_rsp_len);
 
 
 /**************************************************************************************************
 * Function: ql_ble_start_advertising
 *
 * Description:
 *	This function is used to enable BLE broadcast.
 * 
 * Parameters:
 *	duration				[in]		broadcast duration 
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_start_advertising(uint16_t duration);
 
 /**************************************************************************************************
 * Function: ql_ble_stop_advertising
 *
 * Description:
 *	This function is used to stop BLE broadcast.
 * 
 * Parameters:
 *	none
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_stop_advertising(void);
 
 /**************************************************************************************************
 * Function: ql_ble_update_param
 *
 * Description:
 *	This function is used to update connection parameters.
 * 
 * Parameters:
 *	conn_idx				[in]		Connection handle
 *   intv_min      			[in]	    Minimum connection interval
 *   intv_max 				[in]		Maximum connection interval
 *   latency      			[in]		The number of connection intervals that peripheral devices can ignore
 *   sup_to      			[in]		Connection timeout
 *	
 * Return:
 *	result code
 *	
 
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_update_param(uint8_t conn_idx, uint16_t intv_min, uint16_t intv_max, 
                                     uint16_t latency, uint16_t sup_to);
 
 /**************************************************************************************************
 * Function: ql_ble_set_dev_name
 *
 * Description:
 *	This function is used to set the local name.
 * 
 * Parameters:
 *	name				    [in]		device name
 *   name_len      			[in]	    device name length
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_set_dev_name(uint8_t *name , uint8_t name_len);
 
 /**************************************************************************************************
 * Function: ql_ble_get_dev_name
 *
 * Description:
 *	This function is used to get the local name.
 * 
 * Parameters:
 *	name				    [in]		device name
 *   name_len      			[in]	    device name length
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_get_dev_name(uint8_t *name , uint8_t *name_len);
 
 /**************************************************************************************************
 * Function: ql_ble_start_scaning
 *
 * Description:
 *	This function is used to enable BLE scanning.
 * 
 * Parameters:
 *   scan_param 				[in]		Scan parameters
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_start_scaning(ql_ble_scan_param_t scan_param);
 
 
 /**************************************************************************************************
 * Function: ql_ble_stop_scaning
 *
 * Description:
 *	This function is used to stop BLE scanning
 * 
 * Parameters:
 *	none
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_stop_scaning(void);
 
 
 /**************************************************************************************************
 * Function: ql_ble_set_connect_dev_addr
 *
 * Description:
 *	Set the address of the BLE device to be connected.
 * 
 * Parameters:
 *   addr      			    [in]		peer device address parameters
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_set_connect_dev_addr(ql_ble_adv_mac_addr_t *addr);
 
 /**************************************************************************************************
 * Function: ql_ble_start_conn
 *
 * Description:
 *	This function is used to initiate a connection.
 * 
 * Parameters:
 *   intv_min      			[in]		Minimum connection interval
 *   intv_max          		[in]		Maximum connection interval
 *   latency           		[in]		The number of connection intervals that peripheral devices can ignore
 *   sup_to      			[in]		Connection timeout
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_start_conn(uint16_t intv_min,uint16_t intv_max,uint16_t latency, uint16_t sup_to);
 
 /**************************************************************************************************
 * Function: ql_ble_stop_conn
 *
 * Description:
 *	This function is used to cancel the connection program.
 * 
 * Parameters:
 *	none 				
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_stop_conn(void);
 
 /**************************************************************************************************
 * Function: ql_ble_disconnect
 *
 * Description:
 *	This function is used for the module to actively disconnect.
 * 
 * Parameters:
 *	conn_idx				[in]		Connection handle
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_disconnect(uint8_t conidx);
 
 /**************************************************************************************************
 * Function: ql_ble_create_db
 *
 * Description:
 *	This function is used to customize the BLE service.
 * 
 * Parameters:
 *	service 				[in]		BLE service list
 *	svc_id  				[in]		BLE service ID(Not supported yet)
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_create_db(ql_ble_gatt_service_t *service, uint8_t *svc_id);
 
 /**************************************************************************************************
 * Function: ql_ble_gatt_init
 *
 * Description:
 *	This function is used to register the BLE gatt event callback function.
 * 
 * Parameters:
 *	p_client				[in]		BLE gatt event callback function
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_gatt_init(ql_ble_gatt_msg_handler_t gatt_evt);
 
 /**************************************************************************************************
 * Function: ql_ble_gatts_send_ntf_value
 *
 * Description:
 *	This function is used by the module as a peripheral device to send data to the central device through notification.
 * 
 * Parameters:
 *	con_idx				    [in]		Connection handle
 *   svc_id      			[in]	    Service ID 
 *   att_idx 				[in]		Characteristic index
 *   data      			    [in]		data
 *   len      			    [in]		data len
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_gatts_send_ntf_value(uint8_t con_idx, uint8_t svc_id, uint8_t att_idx, uint8_t *data, uint16_t len);
 
 /**************************************************************************************************
 * Function: ql_ble_gatts_send_ind_value
 *
 * Description:
 *	This function is used by the module as a peripheral device to send data to the central device through instructions.
 * 
 * Parameters:
 *	con_idx				    [in]		Connection handle
 *   svc_id      			[in]	    Service ID 
 *   att_idx 				[in]		Characteristic index
 *   data      			    [in]		data
 *   len      			    [in]		data len
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_gatts_send_ind_value(uint8_t con_idx, uint8_t svc_id, uint8_t att_idx, uint8_t *data, uint16_t len);
 
 /**************************************************************************************************
 * Function: ql_ble_gattc_ntf_ind_enable
 *
 * Description:
 *	The module acts as a central device to enable notification or indication of peripheral devices. 
 * 
 * Parameters:
 *	conidx				    [in]		Connection handle
 *   handle      			[in]	    characteristic handle.
 *   ntf_ind  				[in]		0x01 enable notification ,0x02 enable indication
 
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_gattc_ntf_ind_enable(uint8_t conidx, uint8_t handle, bool ntf, bool ind);
 
 /**************************************************************************************************
 * Function: ql_ble_gattc_write_data_req_with_handle
 *
 * Description:
 *	This function is used by the module as a central device to write data in a requested manner 
 *        to the characteristic value handle specified by the peripheral device.
 * 
 * Parameters:
 *	conidx				    [in]		Connection handle
 *   handle      			[in]	    characteristic handle
 *   data 				    [in]		data
 *   data_len 				[in]		data len
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_gattc_write_data_req_with_handle(uint8_t conidx, uint16_t handle, uint8_t *data, uint16_t data_len);
 /**************************************************************************************************
 * Function: ql_ble_gattc_write_data_cmd_with_handle
 *
 * Description:
 *	This function is used by the module as a central device to write data in a command manner
 *        to the characteristic value handle specified by the peripheral device.
 *
 * Parameters:
 *	conidx				    [in]		Connection handle
 *   handle      			[in]	    characteristic handle
 *   data 				    [in]		data
 *   data_len 				[in]		data len
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_gattc_write_data_cmd_with_handle(uint8_t conidx, uint16_t handle, uint8_t *data, uint16_t data_len);
 /**************************************************************************************************
 * Function: ql_ble_read_response_value
 *
 * Description:
 *	The function is used by the module as a peripheral device to send response value
 * 
 * Parameters:
 *	conidx				    [in]		the idx of app connections
 *   len      			    [in]	    the length of attribute's value
 *   buf 				    [in]		attribute's value
 *   svc_id 				    [in]		Service ID 
 *	att_idx                 [in]		The index of the attribute
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_read_response_value(uint8_t conidx, uint32_t len, uint8_t *buf, uint16_t svc_id, uint16_t att_idx);
 
 /**************************************************************************************************
 * Function: ql_ble_gatt_mtu_changes
 *
 * Description:
 *	This function is used to update the MTU value.
 * 
 * Parameters:
 *	conn_idx				[in]		Connection handle
 *	mtu_size				[in]		MTU value
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_gatt_mtu_changes(uint8_t conn_idx, uint16_t mtu_size);
 
 /**************************************************************************************************
 * Function: ql_ble_set_max_mtu
 *
 * Description:
 *	This function is used to set the MTU value.
 * 
 * Parameters:
 *	mtu_size				[in]		MTU value
 *	
 * Return:
 *	result code
 *	
 **************************************************************************************************/
 ql_ble_errcode_t ql_ble_set_max_mtu(uint16_t mtu_size);
 
 
 
 
 /***************************************************************************************************/
 //#else
 /***************************************************************************************************/
 /****************************************DM_BLE*****************************************************/
 /***************************************************************************************************/
 
 
 ql_ble_errcode_t ql_dm_ble_set_dev_name(uint8_t *name , uint8_t name_len);
 
 ql_ble_errcode_t ql_dm_ble_gap_register_callback(ql_ble_gap_cb_t callback);
 
 ql_ble_errcode_t ql_dm_ble_gatts_register_callback(ql_gatts_cb_t callback);
 
 ql_ble_errcode_t ql_dm_ble_gatts_app_register(uint16_t app_id);
 
 ql_ble_errcode_t ql_dm_ble_gap_set_adv_rand_addr(uint8_t *addr);
 
 ql_ble_errcode_t ql_dm_ble_gatts_create_attr_tab(const ql_gatts_attr_db_t *gatts_attr_db,
                                         uint8_t gatts_if,
                                         uint16_t count, uint32_t max_attr_count);
 
 ql_ble_errcode_t ql_dm_ble_gatts_start_service(uint16_t service_attr_handle);
 
 ql_ble_errcode_t ql_dm_ble_gap_set_adv_params(uint8_t instance, const ql_ble_gap_ext_adv_params_t *params);
 
 ql_ble_errcode_t ql_dm_ble_gap_set_adv_data(const uint8_t *adv_data,uint16_t length);
 
 ql_ble_errcode_t ql_dm_ble_gap_set_scan_rsp_data(const uint8_t *adv_data,uint16_t length);
 
 ql_ble_errcode_t ql_dm_ble_gap_start_advertising(void);
 
 ql_ble_errcode_t ql_dm_ble_gap_stop_advertising(void);
 
 ql_ble_errcode_t ql_dm_ble_update_conn_param(ql_bd_addr_t connect_addr, uint16_t intv_min, uint16_t intv_max, 
                                     uint16_t latency, uint16_t sup_to);
 
 ql_ble_errcode_t ql_dm_ble_gatts_send_ntf_value(uint8_t gattc_if ,uint8_t s_conn_ind,uint8_t s_char_attr_handle,uint8_t *data, uint16_t length);
 
 ql_ble_errcode_t ql_dm_ble_gatts_send_ind_value(uint8_t gattc_if ,uint8_t s_conn_ind,uint8_t s_char_attr_handle,uint8_t *data, uint16_t length);
 
 ql_ble_errcode_t ql_dm_ble_disconnect(uint8_t *addr);
 
 ql_ble_errcode_t ql_dm_ble_address_get(uint8_t *mac_addr);
 
 ql_ble_errcode_t ql_dm_ble_set_max_mtu(uint16_t mtu_size);
 
 ql_ble_errcode_t ql_dm_ble_gatts_get_attr_value(uint16_t attr_handle, uint16_t *length, uint8_t **value);
 
 ql_ble_errcode_t ql_dm_ble_set_mtu_req(uint16_t gattc_if ,uint16_t conn_id);
 //#endif
 #endif//QL_BLE_H
 
 
 