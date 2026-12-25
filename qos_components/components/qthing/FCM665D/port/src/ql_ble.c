#include "ql_os.h"
#include "ql_ble.h"

#include "ql_debug.h"

extern bk_bluetooth_status_t bk_bluetooth_get_status(void) __attribute__((weak));

static int ql_ble_bt_status_get(void)
{
    if (bk_bluetooth_get_status) {
        return bk_bluetooth_get_status();
    }
    return -1;
}

//#if 0
/**************************************************************************************************
* Parameter
**************************************************************************************************/
ql_ble_notice_cb   ql_ble_gap_evt_cb;
ql_ble_gatt_msg_handler_t ql_ble_gatt_evt_cb;


typedef struct
{
    //ql_ble_adv_param_t ble_adv_par;
    bd_addr_t   peer_addr;
    uint8_t peer_addr_type;
    beken_semaphore_t sema;
}ql_ble_cntx_s;

static ql_ble_cntx_s ql_ble_cntx = {0};

uint8_t adv_actv_idx  = 0xFF;
uint8_t scan_actv_idx = 0xFF;
uint8_t conn_actv_idx = 0xFF;

/// Advertising data maximum length
#define BK_BLE_ADV_DATA_LEN_MAX               31
/// Scan response data maximum length
#define BK_BLE_SCAN_RSP_DATA_LEN_MAX          31

/**************************************************************************************************
* Function
**************************************************************************************************/

/**************************************************************************************************
* Function: ql_ble_address_get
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
ql_ble_errcode_t ql_ble_address_get(uint8_t *mac_addr)
{
    if(mac_addr == NULL)
    {
        return QL_BLE_ERR_NO_MEM;
    }
    
   bk_bluetooth_get_address(mac_addr);
    
    return QL_BLE_SUCCESS;
}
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
ql_ble_errcode_t ql_ble_init(void)
{

    int ret=0;
    if(1==ql_ble_bt_status_get())
    {       
        return QL_BLE_SUCCESS;
    }
    ret=bk_bluetooth_init();
    if(ret != 0)
    {
        ql_debug(QL_DEBUG_LEVEL_INFO,"\r\n%s\r\n", __func__);
        return QL_BLE_ERR_INIT_STATE;
    }
    return QL_BLE_SUCCESS;
}
/**************************************************************************************************
* Function: ql_ble_deinit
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
ql_ble_errcode_t ql_ble_deinit(void)
{

    int ret=0;
    if(0==ql_ble_bt_status_get())
    {       
        return QL_BLE_SUCCESS;
    }
    ret=bk_bluetooth_deinit();
    if(ret != 0)
    {
        ql_debug(QL_DEBUG_LEVEL_INFO,"\r\n%s\r\n", __func__);
        return QL_BLE_ERR_INIT_STATE;
    }
    return QL_BLE_SUCCESS;
}


/**************************************************************************************************
* Function: ql_ble_gap_event_change_cb
*
* Description:
*	
* 
* Parameters:
*	
*	
* Return:
*	none   
*	
**************************************************************************************************/
static void ql_ble_gap_event_change_cb(ble_notice_t notice, void *param)
{
    ql_ble_gatt_msg_t gatt_msg = {0};
      ql_debug(QL_DEBUG_LEVEL_INFO,"\r\n%s, notice: [%d] \r\n", __func__, notice);
    switch (notice)
    {
        case BLE_5_STACK_OK:
        {
            if(ql_ble_gap_evt_cb) 
            {
                ql_ble_gap_evt_cb(QL_BLE_STACK_OK, NULL);
            }
            
            break;
        }

        case BLE_5_REPORT_ADV:
        {
            ble_recv_adv_t *bk_ble_rep_adv = (ble_recv_adv_t *)param;

            ql_ble_recv_adv_t ql_ble_rep_adv = {0};

            if((bk_ble_rep_adv->evt_type&0x7) == 3)
            {
                ql_ble_rep_adv.adv_type = 0x04;
            }
            else
            if((bk_ble_rep_adv->evt_type&0x7) == 1)
            {
                ql_ble_rep_adv.adv_type = 0x00;
            }
            ql_ble_rep_adv.adv_addr_type = bk_ble_rep_adv->adv_addr_type;
            memcpy((void *)&(ql_ble_rep_adv.adv_addr[0]), (const void *)&(bk_ble_rep_adv->adv_addr[0]), 6);
            ql_ble_rep_adv.data_len = bk_ble_rep_adv->data_len;
            memcpy((void *)ql_ble_rep_adv.data, (const void *)bk_ble_rep_adv->data, bk_ble_rep_adv->data_len);
            ql_ble_rep_adv.rssi = bk_ble_rep_adv->rssi;
            
            if(ql_ble_gap_evt_cb) 
            {
                ql_ble_gap_evt_cb(QL_BLE_REPORT_ADV_EVENT, &ql_ble_rep_adv);
            }
            
            break;
        }

        case BLE_5_MTU_CHANGE:
        {
            ql_ble_mtu_change_t *bk_ble_mtu_chan = (ql_ble_mtu_change_t *)param;

            ql_ble_mtu_change_t ql_ble_mtu_chan = {0};

            ql_ble_mtu_chan.conn_idx = bk_ble_mtu_chan->conn_idx;
            ql_ble_mtu_chan.mtu      = bk_ble_mtu_chan->mtu;//mtu_size
            
            if(ql_ble_gap_evt_cb) 
            {
                ql_ble_gap_evt_cb(QL_BLE_MTU_CHANGE_EVENT, &ql_ble_mtu_chan);
            }
            
            break;
        }

        case BLE_5_CONNECT_EVENT:
        {
            ql_ble_conn_ind_t *bk_ble_conn = (ql_ble_conn_ind_t *)param;
            
            ql_ble_conn_ind_t ql_ble_conn = {0};

            ql_ble_conn.conn_idx = bk_ble_conn->conn_idx;
            ql_ble_conn.peer_addr_type = bk_ble_conn->peer_addr_type;
            memcpy((void *)&(ql_ble_conn.peer_addr[0]), (const void *)&(bk_ble_conn->peer_addr[0]), 6);

            if(ql_ble_gap_evt_cb) 
            {
                ql_ble_gap_evt_cb(QL_BLE_CONNECT_EVENT, &ql_ble_conn);
            }

            break;
        }

        case BLE_5_DISCONNECT_EVENT:
        case BLE_5_INIT_DISCONNECT_EVENT:
        case BLE_5_INIT_CONNECT_FAILED_EVENT:
        {
            ql_ble_discon_ind_t *bk_ble_discon = (ql_ble_discon_ind_t *)param;

            ql_ble_discon_ind_t ql_ble_discon = {0};

            ql_ble_discon.conn_idx = bk_ble_discon->conn_idx;
            ql_ble_discon.reason   = bk_ble_discon->reason;
                
            if(ql_ble_gap_evt_cb) 
            {
                ql_ble_gap_evt_cb(QL_BLE_DISCONNECT_EVENT, &ql_ble_discon);
            }

            break;
        }
        
        case BLE_5_BOND_INFO_REQ_EVENT:
        {
            ql_debug(QL_DEBUG_LEVEL_INFO,"\r\nBLE_5_BOND_INFO_REQ_EVENT\r\n");          
           
            break;
        }

        case BLE_5_INIT_CONNECT_EVENT:
        {           
            ql_ble_conn_ind_t *bk_ble_conn = (ql_ble_conn_ind_t *)param;
            
            ql_ble_conn_ind_t ql_ble_conn = {0};

            ql_ble_conn.conn_idx = bk_ble_conn->conn_idx;
            ql_ble_conn.peer_addr_type = bk_ble_conn->peer_addr_type;
            memcpy((void *)&(ql_ble_conn.peer_addr[0]), (const void *)&(bk_ble_conn->peer_addr[0]), 6);
                
            if(ql_ble_gap_evt_cb) 
            {
                ql_ble_gap_evt_cb(QL_BLE_INIT_CONNECT_EVENT, &ql_ble_conn);
            }

            break;
        }
        
       case BLE_5_CONN_UPDATA_EVENT:
        {
            ql_ble_conn_param_update_ind_t *bk_ble_conn_param = (ql_ble_conn_param_update_ind_t *)param;

            ql_ble_conn_param_update_ind_t  ql_ble_conn_param = {0};
           
            ql_ble_conn_param.conn_idx     = bk_ble_conn_param->conn_idx;
            ql_ble_conn_param.con_interval = bk_ble_conn_param->con_interval;
            ql_ble_conn_param.con_latency  = bk_ble_conn_param->con_latency ;
            ql_ble_conn_param.sup_to       = bk_ble_conn_param->sup_to ;
            
            if(ql_ble_gap_evt_cb) 
            {
                ql_ble_gap_evt_cb(QL_BLE_CONN_PARAM_UPDATE_EVENT, &ql_ble_conn_param);
            }
            
            break;
        } 
          
        case BLE_5_WRITE_EVENT:
        {        
            ble_write_req_t *w_req = (ble_write_req_t *)param;

                memset(&gatt_msg, 0x00, sizeof(ql_ble_gatt_msg_t));
            
                gatt_msg.msg_evt  = QL_BLE_GATT_MSG_WRITE_REQ;
                gatt_msg.conn_idx = w_req->conn_idx;
                gatt_msg.param.report.svc_id   = w_req->prf_id;
                gatt_msg.param.report.att_idx  = w_req->att_idx;
                gatt_msg.param.report.data.len    = w_req->len;
                gatt_msg.param.report.data.data = w_req->value;
                    
                if(ql_ble_gatt_evt_cb) 
                {
                    ql_ble_gatt_evt_cb(&gatt_msg);
                }

            
            
            break;

        }

        case BLE_5_READ_EVENT: {
           

                ble_read_req_t *r_req = (ble_read_req_t *)param;

                memset(&gatt_msg, 0x00, sizeof(ql_ble_gatt_msg_t));
            
                gatt_msg.msg_evt  = QL_BLE_GATT_MSG_READ_REQ;
                gatt_msg.conn_idx = r_req->conn_idx;
                gatt_msg.param.report.svc_id   = r_req->prf_id;
                gatt_msg.param.report.att_idx  = r_req->att_idx;
                gatt_msg.param.report.data.data = r_req->value;
                gatt_msg.param.report.data.len    = r_req->length;               
                    
                if(ql_ble_gatt_evt_cb) 
                {
                    ql_ble_gatt_evt_cb(&gatt_msg);
                }

                
        
        break;
       }
         case BLE_5_SCAN_STOPPED_EVENT:
        {
             ql_debug(QL_DEBUG_LEVEL_INFO,"\r\nBLE_5_SCAN_STOPPED_EVENT\r\n"); 
            break;
        }
        case BLE_5_GAP_CMD_CMP_EVENT:
        {
             ql_debug(QL_DEBUG_LEVEL_INFO,"\r\nGAP command complete(including connection param update, mtu exchange,  phy update...)\r\n"); 
            break;
        }
        default:
            break;
    }
}




/**************************************************************************************************
* Function: ql_ble_cmd_cb
*
* Description:
*	This function is used to process the BLE command callback function.
*
* Parameters:
*	cmd					[in]		BLE command
*	param				[in]		BLE command parameter
**************************************************************************************************/
static void ql_ble_cmd_cb(ble_cmd_t cmd, ble_cmd_param_t *param)
{
	ql_debug(QL_DEBUG_LEVEL_INFO,"\r\n%s,cmd:%d idx:%d status:%d\r\n",__func__, cmd, param->cmd_idx, param->status);
    
    switch(cmd)
    {        
        case BLE_CREATE_ADV:
        case BLE_SET_ADV_DATA:
        case BLE_SET_RSP_DATA:
        case BLE_START_ADV:
      
        case BLE_CREATE_SCAN:
        case BLE_START_SCAN:  
       
        case BLE_INIT_CREATE:
        case BLE_INIT_START_CONN:
        case BLE_INIT_STOP_CONN:
        case BLE_CONN_DIS_CONN:
        case BLE_CONN_UPDATE_PARAM:
        case BLE_DELETE_ADV:
        case BLE_DELETE_SCAN:
        case BLE_CONN_READ_PHY:
        case BLE_CONN_SET_PHY:
        case BLE_CONN_UPDATE_MTU:
        case BLE_SET_ADV_RANDOM_ADDR:
        {
            if(ql_ble_cntx.sema)
            {
                rtos_set_semaphore(&ql_ble_cntx.sema);
            }
            break;
        }

        case BLE_STOP_ADV:
        {
            if(ql_ble_gap_evt_cb) 
            {
                ql_ble_gap_evt_cb(QL_BLE_ADV_STOP_EVENT, NULL);
            }
            
            break;
        }

        case BLE_STOP_SCAN:
        {
            if(ql_ble_gap_evt_cb) 
            {
                ql_ble_gap_evt_cb(QL_BLE_SCAN_STOP_EVENT, NULL);
            }
            
            break; 
        }

        default:
            break;

    }
}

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
ql_ble_errcode_t ql_ble_set_notice_cb(ql_ble_notice_cb callback)
{
    bk_ble_set_notice_cb(ql_ble_gap_event_change_cb);
	ql_ble_gap_evt_cb = callback;

    return QL_BLE_SUCCESS;
}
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
ql_ble_errcode_t ql_ble_set_adv_param(ql_ble_adv_param_t adv_param)
{
    if((adv_param.adv_intv_min < QL_BLE_ADV_INTERVAL_MIN) || (adv_param.adv_intv_min > QL_BLE_ADV_INTERVAL_MAX) || 
       (adv_param.adv_intv_max < QL_BLE_ADV_INTERVAL_MIN) || (adv_param.adv_intv_max > QL_BLE_ADV_INTERVAL_MAX) || 
       (adv_param.adv_intv_min > adv_param.adv_intv_max))
    {
        return QL_BLE_ERR_BLE_PARAM;
    } 

    if((adv_param.chnl_map != QL_BLE_ADV_CHAN_37) && (adv_param.chnl_map != QL_BLE_ADV_CHAN_38) &&
       (adv_param.chnl_map != QL_BLE_ADV_CHAN_39) && (adv_param.chnl_map != QL_BLE_ADV_CHAN_ALL)) 
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    ble_adv_param_t adv_param_t = {0};
    adv_param_t.own_addr_type = adv_param.own_addr_type ;   
    adv_param_t.adv_type = adv_param.adv_type ;
    adv_param_t.chnl_map  = adv_param.chnl_map;
    adv_param_t.adv_prop =adv_param.adv_prop ; 
    adv_param_t.adv_intv_min = adv_param.adv_intv_min;
    adv_param_t.adv_intv_max = adv_param.adv_intv_max;
	adv_param_t.prim_phy =adv_param.prim_phy ;
	adv_param_t.second_phy =adv_param.second_phy ;

    if(adv_actv_idx != 0xFF)
    {
        if(bk_ble_delete_advertising(adv_actv_idx, (ble_cmd_cb_t)ql_ble_cmd_cb) != QL_BLE_SUCCESS)
        {
            return QL_BLE_ERR_BLE_STATUS;
        }

        if(ql_ble_cntx.sema)
        {
            rtos_get_semaphore(&ql_ble_cntx.sema, BEKEN_WAIT_FOREVER);
        }
        adv_actv_idx = 0xFF;
    }
    
    if(adv_actv_idx == 0xFF)
    {
        if(ql_ble_cntx.sema == NULL)
        {
            rtos_init_semaphore(&ql_ble_cntx.sema, 1);
        }
         

      adv_actv_idx = bk_ble_get_idle_actv_idx_handle();

     
        if(bk_ble_create_advertising(adv_actv_idx,&adv_param_t , (ble_cmd_cb_t)ql_ble_cmd_cb) != QL_BLE_SUCCESS)
        {
            return QL_BLE_ERR_BLE_PARAM;
        }
          
        if(ql_ble_cntx.sema)
        {
            rtos_get_semaphore(&ql_ble_cntx.sema, BEKEN_WAIT_FOREVER);
        }
    }

    return QL_BLE_SUCCESS;  
}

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
ql_ble_errcode_t ql_ble_set_adv_data(uint8_t *adv_buff, uint16_t adv_len)
{
    if((adv_len <= 0) || (adv_len > BK_BLE_ADV_DATA_LEN_MAX))
    {
        return QL_BLE_ERR_BLE_PARAM; 
    }

    if(bk_ble_set_adv_data(adv_actv_idx, adv_buff, adv_len, (ble_cmd_cb_t)ql_ble_cmd_cb) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_ADV_DATA;
    }

    if(ql_ble_cntx.sema)
    {
        rtos_get_semaphore(&ql_ble_cntx.sema, BEKEN_WAIT_FOREVER);
    }
    
    return QL_BLE_SUCCESS;  
}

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
ql_ble_errcode_t ql_ble_set_scan_rsp_data(uint8_t *scan_rsp, uint16_t scan_rsp_len)
{
    if((scan_rsp_len <= 0) || (scan_rsp_len > BK_BLE_SCAN_RSP_DATA_LEN_MAX))
    {
        return QL_BLE_ERR_BLE_PARAM; 
    }
    
    if(bk_ble_set_scan_rsp_data(adv_actv_idx, scan_rsp, scan_rsp_len, (ble_cmd_cb_t)ql_ble_cmd_cb) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_ADV_DATA;
    }
    
    if(ql_ble_cntx.sema)
    {
        rtos_get_semaphore(&ql_ble_cntx.sema, BEKEN_WAIT_FOREVER);
    }
    
    return QL_BLE_SUCCESS;  
}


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
ql_ble_errcode_t ql_ble_start_advertising(uint16_t duration)
{
    if(bk_ble_start_advertising(adv_actv_idx, duration, (ble_cmd_cb_t)ql_ble_cmd_cb) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    if(ql_ble_cntx.sema)
    {
        rtos_get_semaphore(&ql_ble_cntx.sema, BEKEN_WAIT_FOREVER);
    }
    
    return QL_BLE_SUCCESS;  
}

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
ql_ble_errcode_t ql_ble_stop_advertising(void)
{
    if(bk_ble_stop_advertising(adv_actv_idx, (ble_cmd_cb_t)ql_ble_cmd_cb) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_STATUS;
    }
    
    return QL_BLE_SUCCESS;  
}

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
*   callback      			[in]		Callback function for update connection parameters command
*	
* Return:
*	result code
*	
**************************************************************************************************/
ql_ble_errcode_t ql_ble_update_param(uint8_t conn_idx, uint16_t intv_min, uint16_t intv_max, 
                                    uint16_t latency, uint16_t sup_to)
{
    if((intv_min < QL_BLE_CONNECT_INTERVAL_MIN) || (intv_min > QL_BLE_CONNECT_INTERVAL_MAX) || 
       (intv_max < QL_BLE_CONNECT_INTERVAL_MIN) || (intv_max > QL_BLE_CONNECT_INTERVAL_MAX) ||
       (intv_min > intv_max))
    {
        return QL_BLE_ERR_BLE_PARAM;
    }

    if((sup_to < QL_BLE_CONNECT_TIMEOUT_MIN) || (sup_to > QL_BLE_CONNECT_TIMEOUT_MAX))
    {
        return QL_BLE_ERR_BLE_PARAM;
    }

    if(((1 + latency)*intv_max*2*1.25) >= (sup_to*10))
    {
        return QL_BLE_ERR_BLE_PARAM;
    }

      ble_conn_param_t conn_param;
      conn_param.intv_min = intv_min;
      conn_param.intv_max = intv_max;
      conn_param.con_latency = latency;
      conn_param.sup_to = sup_to;
     
    if(bk_ble_update_param(conn_idx,  &conn_param) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    if(ql_ble_cntx.sema)
    {
        rtos_get_semaphore(&ql_ble_cntx.sema, BEKEN_WAIT_FOREVER);
    }
    
    return QL_BLE_SUCCESS;  
}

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
ql_ble_errcode_t ql_ble_set_dev_name(uint8_t *name , uint8_t name_len)
{
    if((name_len > QL_BLE_DEVICE_NAME_MAX_LEN) || (name_len <= 0))
    {
        return QL_BLE_ERR_BLE_PARAM;
    }

    if(bk_ble_appm_set_dev_name(name_len, name) == 0)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    return QL_BLE_SUCCESS;  
}
/**************************************************************************************************
* Function: ql_ble_get_dev_name
*
* Description:
*	This function is used to get the local name.
* 
* Parameters:
*	name				    [out]		device name
*   name_len      			[out]	    device name length
*	
* Return:
*	result code
*	
**************************************************************************************************/
ql_ble_errcode_t ql_ble_get_dev_name(uint8_t *name , uint8_t *name_len)
{
    if((name == NULL) ||  (name_len == NULL))
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    uint32_t len = *name_len;
    bk_ble_appm_get_dev_name(name,len);        // Enable CONFIG_BT_DEVICE_NAME_DYNAMIC 
    if(name == NULL)
    {
        return QL_BLE_ERR_BLE_PARAM; 
    }

    return QL_BLE_SUCCESS;
}

/**************************************************************************************************
* Function: ql_ble_start_scaning
*
* Description:
*	This function is used to enable BLE scanning.
* 
* Parameters:
*   actv_idx 				[in]		Obtained idle BLE activity sequence number
*	scan_intv				[in]		Scan interval
*   scan_wd      			[in]	    Scan window
*   callback      			[in]		Callback function to enable BLE scan command
*	
* Return:
*	result code
*	
**************************************************************************************************/
ql_ble_errcode_t ql_ble_start_scaning(ql_ble_scan_param_t scan_param)
{   
   if((scan_param.scan_intv < QL_BLE_SCAN_INTERVAL_MIN) || (scan_param.scan_intv > QL_BLE_SCAN_INTERVAL_MAX) || 
       (scan_param.scan_wd   < QL_BLE_SCAN_WINDOW_MIN)   || (scan_param.scan_wd   > QL_BLE_SCAN_WINDOW_MAX)   || 
       (scan_param.scan_wd   > scan_param.scan_intv))
    {
        return QL_BLE_ERR_BLE_PARAM;
    }   

    if(scan_actv_idx == 0xFF)
    {
        if(ql_ble_cntx.sema == NULL)
        {
            rtos_init_semaphore(&ql_ble_cntx.sema, 1);
        }
        
   
        scan_actv_idx = bk_ble_get_idle_actv_idx_handle();
      
        ble_scan_param_t scan_param_t= {0};
         os_memset(&scan_param_t, 0, sizeof(ble_scan_param_t));
        scan_param_t.scan_intv = scan_param.scan_intv;
        scan_param_t.scan_wd = scan_param.scan_wd;
        scan_param_t.own_addr_type = scan_param.addr_type;
        scan_param_t.scan_phy= scan_param.scan_phy;
        scan_param_t.scan_wd = scan_param.scan_wd ;
        scan_param_t.scan_type = scan_param.scan_type;
        scan_param_t.scan_filter =scan_param.scan_filter;
        if(bk_ble_create_scaning(scan_actv_idx, &scan_param_t, (ble_cmd_cb_t)ql_ble_cmd_cb) != QL_BLE_SUCCESS)
        {
            ql_debug(QL_DEBUG_LEVEL_INFO,"Failed to create_scaning \r\n");
            return QL_BLE_ERR_BLE_PARAM;
            
        }
        
        if(ql_ble_cntx.sema)
        {
            rtos_get_semaphore(&ql_ble_cntx.sema, BEKEN_WAIT_FOREVER);
        }
    }
    
     ql_debug(QL_DEBUG_LEVEL_INFO,"start_scaning \r\n");
    if(bk_ble_start_scaning(scan_actv_idx, (ble_cmd_cb_t)ql_ble_cmd_cb) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    if(ql_ble_cntx.sema)
    {
        rtos_get_semaphore(&ql_ble_cntx.sema, BEKEN_WAIT_FOREVER);
    }
    
    return QL_BLE_SUCCESS;  
}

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
ql_ble_errcode_t ql_ble_stop_scaning(void)
{
    if(bk_ble_stop_scaning(scan_actv_idx, (ble_cmd_cb_t)ql_ble_cmd_cb) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }    
    
    return QL_BLE_SUCCESS;  
}


#define QL_BLE_CONN_PEER_ADDR_TYPE_PUBLIC        0x00
#define QL_BLE_CONN_PEER_ADDR_TYPE_RANDOM        0x01
#define IS_BLE_CONN_DEEV_ADDR_TYPE_VALUS(x)      ((x == QL_BLE_CONN_PEER_ADDR_TYPE_PUBLIC) ||   \
                                                 (x == QL_BLE_CONN_PEER_ADDR_TYPE_RANDOM))
/**************************************************************************************************
* Function: ql_ble_set_connect_dev_addr
*
* Description:
*	Set the address of the BLE device to be connected.
* 
* Parameters:
*   conn_idx      			[in]		BLE activity sequence number
*   addr      			    [in]		MAC address of the connected peripheral device
*	
* Return:
*	result code
*	
**************************************************************************************************/
ql_ble_errcode_t ql_ble_set_connect_dev_addr(ql_ble_adv_mac_addr_t *addr)
{
    memcpy((void *)ql_ble_cntx.peer_addr.addr, (const void *)addr->addr, 6);

  //  ql_ble_cntx.peer_addr_type = addr->addr_type;

     if(!IS_BLE_CONN_DEEV_ADDR_TYPE_VALUS(addr->addr_type))
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    else
    {
        switch (addr->addr_type)
        {
            case QL_BLE_CONN_PEER_ADDR_TYPE_PUBLIC:
            {
                ql_ble_cntx.peer_addr_type = addr->addr_type;
            }
            break;
            case QL_BLE_CONN_PEER_ADDR_TYPE_RANDOM:
            {
                ql_ble_cntx.peer_addr_type = QL_RANDOM_ADDR;
            }
            break;
        default:
            break;
        }
    }

    return QL_BLE_SUCCESS;  
}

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
ql_ble_errcode_t ql_ble_start_conn(uint16_t intv_min,uint16_t intv_max,uint16_t latency, uint16_t sup_to)
{    
    if(conn_actv_idx == 0xFF)
    {
        if(ql_ble_cntx.sema == NULL)
        {
            rtos_init_semaphore(&ql_ble_cntx.sema, 1);
        }
        
        conn_actv_idx = bk_ble_get_idle_conn_idx_handle();

         ql_debug(QL_DEBUG_LEVEL_INFO,"conn_actv_idx : %d \r\n ", conn_actv_idx);
         
        ble_conn_param_t conn_param;
        os_memset(&conn_param, 0, sizeof(ble_conn_param_t));
        conn_param.intv_min = intv_min;
        conn_param.intv_max = intv_max;
        conn_param.con_latency = latency;
        conn_param.sup_to = sup_to;      
        conn_param.init_phys =  INIT_PHY_TYPE_LE_1M | INIT_PHY_TYPE_LE_2M;

        if(bk_ble_create_init(conn_actv_idx, &conn_param, (ble_cmd_cb_t)ql_ble_cmd_cb) != QL_BLE_SUCCESS)
        {
            return QL_BLE_ERR_BLE_PARAM;
        }
       
        
        if(ql_ble_cntx.sema)
        {
            rtos_get_semaphore(&ql_ble_cntx.sema, BEKEN_WAIT_FOREVER);
        }
    }

    ql_debug(QL_DEBUG_LEVEL_INFO,"connecting...\n");
  
        
      if(bk_ble_init_set_connect_dev_addr(conn_actv_idx, &ql_ble_cntx.peer_addr, ql_ble_cntx.peer_addr_type) != QL_BLE_SUCCESS)
  
        {
            return QL_BLE_ERR_BLE_PARAM;
        }

    
 

    if(bk_ble_init_start_conn(conn_actv_idx, (ble_cmd_cb_t)ql_ble_cmd_cb) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    if(ql_ble_cntx.sema)
    {
        rtos_get_semaphore(&ql_ble_cntx.sema, BEKEN_WAIT_FOREVER);
    }
    
    return QL_BLE_SUCCESS;  
}

/**************************************************************************************************
* Function: ql_ble_stop_conn
*
* Description:
*	This function is used to cancel the connection program.
* 
* Parameters:
*	service 				[in]		BLE service list
*	svc_id  				[in]		BLE service ID(Not supported yet)
*	
* Return:
*	result code
*	
**************************************************************************************************/
ql_ble_errcode_t ql_ble_stop_conn(void)
{
    if(bk_ble_init_stop_conn(conn_actv_idx, (ble_cmd_cb_t)ql_ble_cmd_cb) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_STATUS;
    }
    
    if(ql_ble_cntx.sema)
    {
        rtos_get_semaphore(&ql_ble_cntx.sema, BEKEN_WAIT_FOREVER);
    }
    
    return QL_BLE_SUCCESS;  
}

/**************************************************************************************************
* Function: ql_ble_peripheral_disconnect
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
ql_ble_errcode_t ql_ble_disconnect(uint8_t conidx)
{
    if(bk_ble_disconnect(conidx) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    return QL_BLE_SUCCESS;  
}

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
ql_ble_errcode_t ql_ble_create_db(ql_ble_gatt_service_t *service, uint8_t *svc_id)
{        
    if(bk_ble_create_db((struct bk_ble_db_cfg *)service) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }

    return QL_BLE_SUCCESS;  
}

/**************************************************************************************************
* Function: gattc_sdp_charac_callback
*
* Description:
*	
* 
* Parameters:
*	none
*	
* Return:
*	none   
*	
**************************************************************************************************/
static void gattc_sdp_charac_callback(CHAR_TYPE notice,uint8 conidx,uint16_t hdl,uint16_t len,uint8 *data)
{
    ql_debug(QL_DEBUG_LEVEL_INFO,"\r\n %s, notice: [%d] \r\n", __func__, notice);

    ql_ble_gatt_msg_t gatt_msg = {0};

	switch (notice) 
    {
		
        case CHARAC_INDICATE:
        case CHARAC_NOTIFY:
		{
            
            memset(&gatt_msg, 0x00, sizeof(ql_ble_gatt_msg_t));
            
            gatt_msg.msg_evt  = QL_BLE_GATT_MSG_NTF_REQ;
            gatt_msg.conn_idx = conidx;
            gatt_msg.param.report.char_handle = hdl;
            gatt_msg.param.report.data.len    = len;
            gatt_msg.param.report.data.data   = data;
                
            if(ql_ble_gatt_evt_cb) 
            {
                ql_ble_gatt_evt_cb(&gatt_msg);
            }
            
    		break;
        }

		
        
		case CHARAC_READ_DONE:
		{
            
            memset(&gatt_msg, 0x00, sizeof(ql_ble_gatt_msg_t));
            
            gatt_msg.msg_evt  = QL_BLE_GATT_MSG_CMP_EVT;
            gatt_msg.conn_idx = conidx;
            gatt_msg.param.op.operation = QL_BLE_GATT_OP_READ;
            gatt_msg.param.op.status    = 0;
            
            if(ql_ble_gatt_evt_cb) 
            {
                ql_ble_gatt_evt_cb(&gatt_msg);
            }
    		break;
        }
        
		case CHARAC_WRITE_DONE:
		{
            memset(&gatt_msg, 0x00, sizeof(ql_ble_gatt_msg_t));
            
            gatt_msg.msg_evt  = QL_BLE_GATT_MSG_CMP_EVT;
            gatt_msg.conn_idx = conidx;
            gatt_msg.param.op.operation = QL_BLE_GATT_OP_WRITE_REQ;
            gatt_msg.param.op.status    = 0;
            
            if(ql_ble_gatt_evt_cb) 
            {
                ql_ble_gatt_evt_cb(&gatt_msg);
            }
    		break;
		}
        
		default:
			break;
	}
}


    



/**************************************************************************************************
* Function: gattc_sdp_comm_callback
*
* Description:
*	
* 
* Parameters:
*	none
*	
* Return:
*	none   
*	
**************************************************************************************************/
static void gattc_sdp_comm_callback( MASTER_COMMON_TYPE notice, uint8_t con_idx,void *param)
{
  //ql_debug(QL_DEBUG_LEVEL_INFO,"\r\n %s, con_idx: [%d], notice: [%d] \r\n", __func__, con_idx, notice);
    
    ql_ble_gatt_msg_t gatt_msg = {0};
  
    switch(notice)
    {
        case MST_TYPE_SVR_UUID:
        {
			struct ble_sdp_svc_ind *srv_ind = (struct ble_sdp_svc_ind*)param;
            memset(&gatt_msg, 0x00, sizeof(ql_ble_gatt_msg_t));

            gatt_msg.msg_evt  = QL_BLE_GATT_MSG_DISC_SVC;
            gatt_msg.conn_idx = con_idx;          
            gatt_msg.param.svc_disc.uuid_len = srv_ind->uuid_len;                      
            memcpy((void *)gatt_msg.param.svc_disc.uuid, srv_ind->uuid, 2);
            gatt_msg.param.svc_disc.start_hdl = srv_ind->start_hdl;
            gatt_msg.param.svc_disc.end_hdl   = srv_ind->end_hdl;
            if(ql_ble_gatt_evt_cb) 
            {
                ql_ble_gatt_evt_cb(&gatt_msg);
            }
        }
        break;

        case MST_TYPE_ATT_UUID:
        {

                struct ble_sdp_char_inf *char_inf = (struct ble_sdp_char_inf*)param;             
                memset(&gatt_msg, 0x00, sizeof(ql_ble_gatt_msg_t));
               //  ql_debug(QL_DEBUG_LEVEL_INFO,"char_inf->uuid_len %d",char_inf->uuid_len);  
                gatt_msg.msg_evt  = QL_BLE_GATT_MSG_DISC_CHAR;
                gatt_msg.conn_idx = con_idx;          
                gatt_msg.param.char_disc.uuid_len = char_inf->uuid_len;    
                memcpy((void *)gatt_msg.param.char_disc.uuid,char_inf->uuid, 2);
                gatt_msg.param.char_disc.char_handle = char_inf->char_hdl;
                gatt_msg.param.char_disc.handle   = char_inf->val_hdl;
                gatt_msg.param.char_disc.prop     = char_inf->prop; 
                
                if(ql_ble_gatt_evt_cb) 
                {
                    ql_ble_gatt_evt_cb(&gatt_msg);
                }
        }   
         break;

        case MST_TYPE_ATT_DESC:
        {
                    struct ble_sdp_char_desc_inf *desc_inf = (struct ble_sdp_char_desc_inf*)param;                
                    memset(&gatt_msg, 0x00, sizeof(ql_ble_gatt_msg_t));
                    //ql_debug(QL_DEBUG_LEVEL_INFO,"desc_inf->uuid_len %d",desc_inf->uuid_len);  
                    gatt_msg.msg_evt  = QL_BLE_GATT_MSG_DISC_CHAR_DESC;
                    gatt_msg.conn_idx = con_idx;           
                    gatt_msg.param.desc_disc.uuid_len = desc_inf->uuid_len;  
                    memcpy((void *)gatt_msg.param.desc_disc.uuid,desc_inf->uuid, 2);                                
                    gatt_msg.param.desc_disc.handle = desc_inf->desc_hdl;
                       
                       if(ql_ble_gatt_evt_cb) 
                       {
                           ql_ble_gatt_evt_cb(&gatt_msg);
                       }
             
                    
         }           
         break;
        
         
        case MST_TYPE_SDP_END:
            
          ql_debug(QL_DEBUG_LEVEL_INFO,"\r\n MST_TYPE_SDP_END\r\n");  
           memset(&gatt_msg, 0x00, sizeof(ql_ble_gatt_msg_t));
            
            gatt_msg.msg_evt  = QL_BLE_GATT_MSG_CMP_EVT;
            gatt_msg.conn_idx = con_idx;
            gatt_msg.param.op.operation = QL_BLE_GATT_OP_PEER_SVC_DISC_END;
            gatt_msg.param.op.status    = 0;
            
            if(ql_ble_gatt_evt_cb) 
            {
                ql_ble_gatt_evt_cb(&gatt_msg);
            }

        break;

        case MST_TYPE_ATTC_WRITE_NO_RESPONSE:
               ql_debug(QL_DEBUG_LEVEL_INFO,"\r\n MST_TYPE_ATTC_WRITE_NO_RESPONSE\r\n"); 
            break;

        case MST_TYPE_UPP_ASK:
            ql_debug(QL_DEBUG_LEVEL_INFO,"\r\n update the parameter\r\n");
            break;
        default:
            break;
}

}



/**************************************************************************************************
* Function: ql_ble_gatt_init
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
ql_ble_errcode_t ql_ble_gatt_init(ql_ble_gatt_msg_handler_t gatt_evt)
{
    bk_ble_register_app_sdp_common_callback((app_sdp_comm_callback)gattc_sdp_comm_callback);
    bk_ble_register_app_sdp_charac_callback((app_sdp_charac_callback)gattc_sdp_charac_callback);

    ql_ble_gatt_evt_cb = gatt_evt;
    
    return QL_BLE_SUCCESS;  
}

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
ql_ble_errcode_t ql_ble_gatts_send_ntf_value(uint8_t con_idx, uint8_t svc_id, uint8_t att_idx, uint8_t *data, uint16_t len)
{
    if(bk_ble_send_noti_value(con_idx, len, data, svc_id, att_idx) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }    
    
    return QL_BLE_SUCCESS;  
}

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

ql_ble_errcode_t ql_ble_gatts_send_ind_value(uint8_t con_idx, uint8_t svc_id, uint8_t att_idx, uint8_t *data, uint16_t len)
{
     if(bk_ble_send_ind_value(con_idx, len, data, svc_id, att_idx) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    return QL_BLE_SUCCESS;  
}



/**************************************************************************************************
* Function: ql_ble_gattc_ntf_ind_enable
*
* Description:
*	The module acts as a central device to enable notification or indication of peripheral devices. 
* 
* Parameters:
*	conidx				    [in]		Connection handle
*   chara_handle			[in]	    characteristic handle.
*   ntf 				    [in]		Whether to enable notifications. 
*   ind 				    [in]		Whether to enable instructions. 
*   callback 				[in]		callback. 
*	
* Return:
*	result code
*	
**************************************************************************************************/
ql_ble_errcode_t ql_ble_gattc_ntf_ind_enable(uint8_t conidx, uint8_t handle, bool ntf, bool ind)
{
    uint8_t data = 0;

    if(ntf)
    {
        data = 0x01;
    }

    if(ind)
    {
        data = 0x02;
    }

    if((ntf == false) && (ind == false))
    {
        data = 0x00;
    }
    
    if(bk_ble_gatt_write_ccc(conidx, handle,  data) != QL_BLE_SUCCESS)
    {            
        return QL_BLE_ERR_BLE_PARAM;
    }
    else
    {
        return QL_BLE_SUCCESS;  
    }
}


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
ql_ble_errcode_t ql_ble_gattc_write_data_req_with_handle(uint8_t conidx, uint16_t handle, uint8_t *data, uint16_t data_len)
{
    if(bk_ble_gatt_write_value(conidx, handle, data_len, data) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    else
    {
        return QL_BLE_SUCCESS;
    }
}

/**************************************************************************************************
* Function: ql_ble_gattc_write_data_cmd_with_handle
*
* Description:
*	The function is used by the module as a central device to specify a handle to the peripheral
*       device and write data in the form of commands.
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
ql_ble_errcode_t ql_ble_gattc_write_data_cmd_with_handle(uint8_t conidx, uint16_t handle, uint8_t *data, uint16_t data_len)
{
    if(bk_ble_gattc_write(conidx, handle, data, data_len,1) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    else
    {
        return QL_BLE_SUCCESS;
    }
}
/**************************************************************************************************
* Function: ql_ble_read_response_value
* Description:
*	The function is used by the module as a peripheral device to send response value
* 
* Parameters:
*	conidx				    [in]		the idx of app connections
*   len      			    [in]	    the length of attribute's value
*   buf 				    [in]		attribute's value
*   prf_id 				    [in]		The id of the profile 
*	att_idx                 [in]		The index of the attribute
* Return:
*	result code
*	
**************************************************************************************************/
ql_ble_errcode_t ql_ble_read_response_value(uint8_t conidx, uint32_t len, uint8_t *buf, uint16_t svc_id, uint16_t att_idx)
{
    if(bk_ble_read_response_value(conidx, len,  buf, svc_id,  att_idx) != 0)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
        
    return QL_BLE_SUCCESS;
}

/**************************************************************************************************
* Function: ql_ble_gatt_mtu_changes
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
ql_ble_errcode_t ql_ble_gatt_mtu_changes(uint8_t conn_idx, uint16_t mtu_size)
{
  
    return   bk_ble_gatt_mtu_change(conn_idx);
}

/**************************************************************************************************
* Function: ql_ble_set_max_mtu
*
* Description:
*	This function is used to Set maximal Exchange MTU.
* 
* Parameters:
*	mtu_size				[in]		MTU value
*	
* Return:
*	result code
*	
**************************************************************************************************/
ql_ble_errcode_t ql_ble_set_max_mtu(uint16_t mtu_size)
{
  
    return   bk_ble_set_max_mtu(mtu_size);
}


//#else
/***************************************************************************************************/
/****************************************DM_BLE*****************************************************/
/***************************************************************************************************/


ql_ble_errcode_t ql_dm_ble_set_dev_name(uint8_t *name , uint8_t name_len)
{
    if((name_len > QL_BLE_DEVICE_NAME_MAX_LEN) || (name_len <= 0))
    {
        return QL_BLE_ERR_BLE_PARAM;
    }

    if(bk_ble_gap_set_device_name((char *) name) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    return QL_BLE_SUCCESS;  
}

ql_ble_errcode_t ql_dm_ble_gap_register_callback(ql_ble_gap_cb_t callback)
{
   if(bk_ble_gap_register_callback((bk_ble_gap_cb_t)callback)!= QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
	//ql_ble_gap_evt_cb = callback;

    return QL_BLE_SUCCESS;
}

ql_ble_errcode_t ql_dm_ble_gatts_register_callback(ql_gatts_cb_t callback)
{
   if(bk_ble_gatts_register_callback((bk_gatts_cb_t)callback)!= QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }

    return QL_BLE_SUCCESS;
}

ql_ble_errcode_t ql_dm_ble_gatts_app_register(uint16_t app_id)
{
    if(bk_ble_gatts_app_register(app_id) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    return QL_BLE_SUCCESS;  
}

ql_ble_errcode_t ql_dm_ble_gap_set_adv_rand_addr(uint8_t *addr)
{
    if(bk_ble_gap_set_adv_rand_addr(0,addr) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    return QL_BLE_SUCCESS;  
}

ql_ble_errcode_t ql_dm_ble_gatts_create_attr_tab(const ql_gatts_attr_db_t *gatts_attr_db,
                                        uint8_t gatts_if,
                                        uint16_t count, uint32_t max_attr_count)
{

    if(bk_ble_gatts_create_attr_tab((bk_gatts_attr_db_t *)gatts_attr_db, gatts_if, count, max_attr_count) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    return QL_BLE_SUCCESS;  
}

ql_ble_errcode_t ql_dm_ble_gatts_start_service(uint16_t service_attr_handle)
{
    if(bk_ble_gatts_start_service(service_attr_handle) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    return QL_BLE_SUCCESS;  
}

ql_ble_errcode_t ql_dm_ble_gap_set_adv_params(uint8_t instance, const ql_ble_gap_ext_adv_params_t *params)
{
    if(params == NULL)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    bk_ble_gap_ext_adv_params_t adv_param = {
        .type = params->type,
        .interval_min = params->interval_min,
        .interval_max = params->interval_max,
        .channel_map = params->channel_map,
        .filter_policy = params->filter_policy,
        .primary_phy = params->primary_phy,
        .secondary_phy = params->secondary_phy,
        .sid = params->sid,
        .scan_req_notif = params->scan_req_notif,
        .own_addr_type = params->own_addr_type,//
    };
    if(bk_ble_gap_set_adv_params(instance, &adv_param)!= QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }

    return QL_BLE_SUCCESS;
}

ql_ble_errcode_t ql_dm_ble_gap_set_adv_data(const uint8_t *adv_data,uint16_t length)
{
     if((length <= 0) || (length > BK_BLE_ADV_DATA_LEN_MAX))
    {
        return QL_BLE_ERR_BLE_PARAM; 
    }
    if(bk_ble_gap_set_adv_data_raw(0, length, (const uint8_t *)adv_data) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    return QL_BLE_SUCCESS;
}

ql_ble_errcode_t ql_dm_ble_gap_set_scan_rsp_data(const uint8_t *adv_data,uint16_t length)
{
    if((length <= 0) || (length > BK_BLE_SCAN_RSP_DATA_LEN_MAX))
    {
        return QL_BLE_ERR_BLE_PARAM; 
    }
    if(bk_ble_gap_set_scan_rsp_data_raw(0, length, (const uint8_t *)adv_data) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    return QL_BLE_SUCCESS;
}

ql_ble_errcode_t ql_dm_ble_gap_start_advertising(void)
{
    bk_ble_gap_ext_adv_t ext_adv_param = {0};
    ext_adv_param.duration = 0;
    ext_adv_param.instance = 0;
    ext_adv_param.max_events = 0;
    if(bk_ble_gap_adv_start(1, &ext_adv_param) != QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    return QL_BLE_SUCCESS;  
}

ql_ble_errcode_t ql_dm_ble_gap_stop_advertising(void)
{
    uint8_t instance = 0;
    if(bk_ble_gap_adv_stop(1, &instance)!= QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    return QL_BLE_SUCCESS;  
}

ql_ble_errcode_t ql_dm_ble_update_conn_param(ql_bd_addr_t connect_addr, uint16_t intv_min, uint16_t intv_max, 
                                    uint16_t latency, uint16_t sup_to)
{
    if((intv_min < QL_BLE_CONNECT_INTERVAL_MIN) || (intv_min > QL_BLE_CONNECT_INTERVAL_MAX) || 
       (intv_max < QL_BLE_CONNECT_INTERVAL_MIN) || (intv_max > QL_BLE_CONNECT_INTERVAL_MAX) ||
       (intv_min > intv_max))
    {
        return QL_BLE_ERR_BLE_PARAM;
    }

    if((sup_to < QL_BLE_CONNECT_TIMEOUT_MIN) || (sup_to > QL_BLE_CONNECT_TIMEOUT_MAX))
    {
        return QL_BLE_ERR_BLE_PARAM;
    }

    if(((1 + latency)*intv_max*2*1.25) >= (sup_to*10))
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    bk_ble_conn_update_params_t conn_param =
        {
            .min_int = intv_min,
            .max_int = intv_max,
            .latency = latency,
            .timeout = sup_to,
        };

    memcpy(&conn_param.bda, connect_addr, sizeof(ql_bd_addr_t));

    if(bk_ble_gap_update_conn_params(&conn_param)!= QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    
    return QL_BLE_SUCCESS;  
}

ql_ble_errcode_t ql_dm_ble_gatts_send_ntf_value(uint8_t gattc_if ,uint8_t s_conn_ind,uint8_t s_char_attr_handle,uint8_t *data, uint16_t length)
{
    if (s_conn_ind == 0xFF)
    {
       
        return QL_BLE_ERR_BLE_PARAM;
    }
    else
    {
       
        if(bk_ble_gatts_send_indicate(gattc_if, s_conn_ind, s_char_attr_handle, length, data, 0)!= QL_BLE_SUCCESS)
        {
            return QL_BLE_ERR_BLE_PARAM;
        }
        return BK_OK;
    }
}

ql_ble_errcode_t ql_dm_ble_gatts_send_ind_value(uint8_t gattc_if ,uint8_t s_conn_ind,uint8_t s_char_attr_handle,uint8_t *data, uint16_t length)
{
    if (s_conn_ind == 0xFF)
    {
       
        return QL_BLE_ERR_BLE_PARAM;
    }
    else
    {
       
        if(bk_ble_gatts_send_indicate(gattc_if, s_conn_ind, s_char_attr_handle, length, data, 1)!= QL_BLE_SUCCESS)
        {
            return QL_BLE_ERR_BLE_PARAM;
        }
        return BK_OK;
    }
}

ql_ble_errcode_t ql_dm_ble_disconnect(uint8_t *addr)
{
    
    if(bk_ble_gap_disconnect(addr)!= QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    return QL_BLE_SUCCESS;  
}


ql_ble_errcode_t ql_dm_ble_address_get(uint8_t *mac_addr)
{
    if(mac_addr == NULL)
    {
        return QL_BLE_ERR_NO_MEM;
    }   

    uint8_t *identity_addr = mac_addr;
    if(bk_get_mac((uint8_t *)identity_addr, MAC_TYPE_BLUETOOTH)!= QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }

    return QL_BLE_SUCCESS;
}



ql_ble_errcode_t ql_dm_ble_set_max_mtu(uint16_t mtu_size)
{
  
    return bk_ble_gatt_set_local_mtu(mtu_size);
}

ql_ble_errcode_t ql_dm_ble_set_mtu_req(uint16_t gattc_if ,uint16_t conn_id)
{
    return bk_ble_gattc_send_mtu_req(gattc_if ,conn_id);
}

ql_ble_errcode_t ql_dm_ble_gatts_get_attr_value(uint16_t attr_handle, uint16_t *length, uint8_t **value)
{
    if(length == NULL || value == NULL)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }

    if(bk_ble_gatts_get_attr_value(attr_handle, length, value)!= QL_BLE_SUCCESS)
    {
        return QL_BLE_ERR_BLE_PARAM;
    }
    
    return QL_BLE_SUCCESS;  
}



//#endif
















