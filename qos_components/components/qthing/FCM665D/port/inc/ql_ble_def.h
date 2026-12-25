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

#ifndef QL_BLE_DEF_H
#define QL_BLE_DEF_H

#ifdef __cplusplus
extern "C" {
#endif

#include "ql_type.h"

/**************************************************************************************************
* define
**************************************************************************************************/
#define QL_BLE_ADV_INTERVAL_MIN     32     //UNIT:0.625MS
#define QL_BLE_ADV_INTERVAL_MAX     16384  //UNIT:0.625MS
#define QL_BLE_SCAN_INTERVAL_MIN    18     //UNIT:0.625MS
#define QL_BLE_SCAN_INTERVAL_MAX    4096   //UNIT:0.625MS
#define QL_BLE_SCAN_WINDOW_MIN      17     //UNIT:0.625MS
#define QL_BLE_SCAN_WINDOW_MAX      4096   //UNIT:0.625MS
#define QL_BLE_CONNECT_INTERVAL_MIN 6      //UNIT:1.25MS
#define QL_BLE_CONNECT_INTERVAL_MAX 3200   //UNIT:1.25MS
#define QL_BLE_CONNECT_TIMEOUT_MIN  10     //UNIT:10MS
#define QL_BLE_CONNECT_TIMEOUT_MAX  3200   //UNIT:10MS
#define QL_BLE_DEVICE_NAME_MAX_LEN  18


enum
{
    /// Disable access
    QL_BLE_PERM_RIGHT_DISABLE   = 0,
    /// Enable access
    QL_BLE_PERM_RIGHT_ENABLE   = 1,
};

 enum
{
  /// 16  bits UUID
  QL_BLE_PERM_RIGHT_UUID_16   = 0,
  /// 32  bits UUID
  QL_BLE_PERM_RIGHT_UUID_32   = 1,
  /// 128 bits UUID
  QL_BLE_PERM_RIGHT_UUID_128  = 2,
  /// Invalid
  QL_BLE_PERM_UUID_RFU        = 3,

};

typedef enum
{
    /// Attribute Value is included
    QL_BLE_VALUE_INCL_MASK  = 0x800,
    QL_BLE_VALUE_INCL_POS   = 11,
    /// Check Encryption key size Mask
    QL_BLE_EKS_MASK         = 0x1000,
    QL_BLE_EKS_POS          = 12,
    /// UUID Length
    QL_BLE_UUID_LEN_MASK    = 0x6000,
    QL_BLE_UUID_LEN_POS     = 13,
    /// Read trigger Indication
    QL_BLE_RI_MASK          = 0x8000,
    QL_BLE_RI_POS           = 15,
} QL_ble_ext_perm_mask;

typedef enum
{
    /// Task that manage service is multi-instantiated
    QL_BLE_SVC_MI_MASK        = 0x01,
    QL_BLE_SVC_MI_POS         = 0,
    /// Check Encryption key size for service Access
    QL_BLE_SVC_EKS_MASK       = 0x02,
    QL_BLE_SVC_EKS_POS        = 1,
    /// Service Permission authentication
    QL_BLE_SVC_AUTH_MASK      = 0x0C,
    QL_BLE_SVC_AUTH_POS       = 2,
    /// Disable the service
    QL_BLE_SVC_DIS_MASK       = 0x10,
    QL_BLE_SVC_DIS_POS        = 4,
    /// Service UUID Length
    QL_BLE_SVC_UUID_LEN_MASK  = 0x60,
    QL_BLE_SVC_UUID_LEN_POS   = 5,
    /// Service type Secondary
    QL_BLE_SVC_SECONDARY_MASK = 0x80,
    QL_BLE_SVC_SECONDARY_POS  = 7,
} QL_ble_svc_perm_mask;

typedef enum
{
    /// Read Permission Mask
    QL_BLE_RP_MASK             = 0x0003,
    QL_BLE_RP_POS              = 0,
    /// Write Permission Mask
    QL_BLE_WP_MASK             = 0x000C,
    QL_BLE_WP_POS              = 2,
    /// Indication Access Mask
    QL_BLE_IP_MASK            = 0x0030,
    QL_BLE_IP_POS             = 4,
    /// Notification Access Mask
    QL_BLE_NP_MASK            = 0x00C0,
    QL_BLE_NP_POS             = 6,
    /// Broadcast descriptor present
    QL_BLE_BROADCAST_MASK     = 0x0100,
    QL_BLE_BROADCAST_POS      = 8,
    /// Read Access Mask
    QL_BLE_RD_MASK            = 0x0200,
    QL_BLE_RD_POS             = 9,
    /// Write Command Enabled attribute Mask
    QL_BLE_WRITE_COMMAND_MASK = 0x0400,
    QL_BLE_WRITE_COMMAND_POS  = 10,
    /// Write Request Enabled attribute Mask
    QL_BLE_WRITE_REQ_MASK     = 0x0800,
    QL_BLE_WRITE_REQ_POS      = 11,
    /// Notification Access Mask
    QL_BLE_NTF_MASK           = 0x1000,
    QL_BLE_NTF_POS            = 12,
    /// Indication Access Mask
    QL_BLE_IND_MASK           = 0x2000,
    QL_BLE_IND_POS            = 13,
    /// Write Signed Enabled attribute Mask
    QL_BLE_WRITE_SIGNED_MASK  = 0x4000,
    QL_BLE_WRITE_SIGNED_POS   = 14,
    /// Extended properties descriptor present
    QL_BLE_EXT_MASK           = 0x8000,
    QL_BLE_EXT_POS            = 15,
} QL_ble_perm_mask;


#define QL_PERM_SET(access, right)   (((QL_BLE_PERM_RIGHT_ ## right) << (QL_BLE_ ## access ## _POS)) & (QL_BLE_ ## access ## _MASK))

/**************************************************************************************************
* enum
**************************************************************************************************/

//// @brief BLE stack error code
typedef enum
{
    QL_BLE_SUCCESS = 0,
	QL_BLE_ERR_PROFILE,
	QL_BLE_ERR_CREATE_DB,
	QL_BLE_ERR_CMD_NOT_SUPPORT,
	QL_BLE_ERR_UNKNOW_IDX,
	QL_BLE_ERR_BLE_STATUS,
	QL_BLE_ERR_BLE_PARAM,
	QL_BLE_ERR_ADV_DATA,
	QL_BLE_ERR_CMD_RUN,
	QL_BLE_ERR_NO_MEM,
	QL_BLE_ERR_INIT_CREATE,
	QL_BLE_ERR_INIT_STATE,
	QL_BLE_ERR_ATTC_WRITE,
	QL_BLE_ERR_ATTC_WRITE_UNREGISTER,
    QL_BLE_ERR_NOT_SUPPORT,
}ql_ble_errcode_t;
    

//// @brief BLE stack notify event
typedef enum
{
    QL_BLE_STACK_OK = 0,
    QL_BLE_REPORT_ADV_EVENT,
    QL_BLE_MTU_CHANGE_EVENT,
    QL_BLE_CONNECT_EVENT,
    QL_BLE_DISCONNECT_EVENT,
    QL_BLE_INIT_CONNECT_EVENT,
    QL_BLE_ADV_STOP_EVENT,
    QL_BLE_SCAN_STOP_EVENT,
    QL_BLE_CONN_PARAM_UPDATE_EVENT,
    QL_BLE_LINK_RSSI_EVENT,
    QL_BLE_SEC_MASTER_AUTH_REQ,
    QL_BLE_SEC_MASTER_ENCRYPT,
    QL_BLE_SEC_SLAVE_ENCRYPT,
    QL_BLE_BOND_START_EVENT,
    QL_BLE_SEC_PEER_IDENTITY_ADDR,
    QL_BLE_BOND_FAIL_EVENT,  
}ql_ble_notify_t;


/// @brief BLE stack adv type
typedef enum
{
  QL_BLE_ADV_MODE_UNDIRECT                        = 0x01, // scannalbe & connectable
  QL_BLE_ADV_MODE_DIRECT                          = 0x02, // non-scannalbe & connectable
  QL_BLE_ADV_MODE_NON_CONN_NON_SCAN               = 0x03, // non-scannalbe & non-connectable
  QL_BLE_ADV_MODE_NON_CONN_SCAN                   = 0x04, // scannalbe & non-connectable
  QL_BLE_ADV_MODE_HDC_DIRECT                      = 0x05, // non-scannalbe & connectable
  QL_BLE_ADV_MODE_BEACON                          = 0x06, // non-scannalbe & non-connectable
  QL_BLE_ADV_MODE_CUSTOM                          = 0x07, // scannalbe & connectable & custom adv type flags
  QL_BLE_ADV_MODE_EXTEND_CONN_UNDIRECT            = 0x11,
  QL_BLE_ADV_MODE_EXTEND_CONN_DIRECT              = 0x12,
  QL_BLE_ADV_MODE_EXTEND_NON_CONN_SCAN            = 0x13,
  QL_BLE_ADV_MODE_EXTEND_NON_CONN_SCAN_DIRECT     = 0x14,
  QL_BLE_ADV_MODE_EXTEND_NON_CONN_NON_SCAN        = 0x15,
  QL_BLE_ADV_MODE_EXTEND_NON_CONN_NON_SCAN_DIRECT = 0x16,
  QL_BLE_ADV_MODE_PER_ADV_UNDIRECT                = 0x21,
  QL_BLE_ADV_MODE_PER_ADV_DIRECT                  = 0x22,
}ql_ble_adv_mode_t;



/// @brief BLE stack adv channel
typedef enum
{
    QL_BLE_ADV_CHAN_37  = 0x01,
    QL_BLE_ADV_CHAN_38  = 0x02,
    QL_BLE_ADV_CHAN_39  = 0x04,
    QL_BLE_ADV_CHAN_ALL = 0X07,
}ql_ble_adv_channel_t;


/// @brief BLE stack address type  
typedef enum
{
   /// Public or Private Static Address according to device address configuration
   
    QL_PUBLIC_OR_STATIC_ADDR,

    /// Generated resolvable private random or random address, will auto refresh periodic
    /// Attention: RPA is not used now, so set will be random
    QL_GEN_RSLV_OR_RANDOM_ADDR,

    /// Generated non-resolvable private random or random address, will auto refresh periodic
    /// Attention: NRPA is not used now, so set will be random
    QL_GEN_NON_RSLV_OR_RANDOM_ADDR,

    /// public addr
    QL_PUBLIC_ADDR,

    ///use bk_ble_set_adv_random_addr addr
    QL_RANDOM_ADDR,
}ql_ble_addr_type_t;


typedef enum 
{
    /// Legacy advertising
    QL_ADV_TYPE_LEGACY = 0,
    /// Extended advertising
    QL_ADV_TYPE_EXTENDED,
    /// Periodic advertising
    QL_ADV_TYPE_PERIODIC,
}ql_adv_type_t;
/// Advertising properties bit field bit positions
typedef enum 
{
    /// Indicate that advertising is connectable, reception of CONNECT_REQ or AUX_CONNECT_REQ
    /// PDUs is accepted. Not applicable for periodic advertising.
    QL_ADV_PROP_CONNECTABLE_BIT     = 1,

    /// Indicate that advertising is scannable, reception of SCAN_REQ or AUX_SCAN_REQ PDUs is
    /// accepted
    QL_ADV_PROP_SCANNABLE_BIT       = 2,

    /// Indicate that advertising targets a specific device. Only apply in following cases:
    ///   - Legacy advertising: if connectable
    ///   - Extended advertising: connectable or (non connectable and non discoverable)
    QL_ADV_PROP_DIRECTED_BIT        = 4,

    /// Indicate that High Duty Cycle has to be used for advertising on primary channel
    /// Apply only if created advertising is not an extended advertising
    QL_ADV_PROP_HDC_BIT             = 8,

    /// Use legacy advertising PDUs
    QL_ADV_PROP_PROP_LEGACY_BIT     = 16,

    /// Enable anonymous mode. Device address won't appear in send PDUs
    /// Valid only if created advertising is an extended advertising
    QL_ADV_PROP_ANONYMOUS_BIT       = 32,

    /// Include TX Power in the extended header of the advertising PDU.
    /// Valid only if created advertising is not a legacy advertising
    QL_ADV_PROP_TX_PWR_BIT          = 64
}ql_adv_prop_bf_t;



/// @brief BLE stack adv filter
typedef enum
{
  QL_BLE_ADV_ALLOW_SCAN_ANY_CON_ANY   = 0x00,
  QL_BLE_ADV_ALLOW_SCAN_WLST_CON_ANY  = 0x01,
  QL_BLE_ADV_ALLOW_SCAN_ANY_CON_WLST  = 0x02,
  QL_BLE_ADV_ALLOW_SCAN_WLST_CON_WLST = 0x03,
}ql_ble_adv_filter_t;

/// @brief BLE stack adv discover mode
typedef enum
{
  QL_BLE_ADV_DISC_MODE_GEN_DISC = 0, 
  QL_BLE_ADV_DISC_MODE_LIM_DISC = 1,
  QL_BLE_ADV_DISC_MODE_NON_DISC = 2,
  QL_BLE_ADV_DISC_MODE_MAX      = 3,
}ql_ble_adv_disc_mode_t;

/// @brief BLE stack scan mode
typedef enum
{
  QL_BLE_SCAN_MODE_GEN_DISC = 0,     /// General discoverable
  QL_BLE_SCAN_MODE_OBSERVER = 1,     /// Observer
  QL_BLE_SCAN_MODE_MAX      = 3,
}ql_ble_scan_mode_t;

typedef enum
{
    QL_BLE_IO_CAP_DISPLAY_ONLY        = 0x00,
    QL_BLE_IO_CAP_DISPLAY_YES_NO      = 0x01,
    QL_BLE_IO_CAP_KEYBOARD_ONLY       = 0x02,
    QL_BLE_IO_CAP_NO_INPUT_NO_OUTPUT  = 0x03, 
    QL_BLE_IO_CAP_KEYBOARD_DISPLAY    = 0x04,
}ql_ble_io_cap_t;



/// @brief BLE stack gatt message type
typedef enum
{
    QL_BLE_GATT_MSG_READ_REQ,             //!< GATT read request
    QL_BLE_GATT_MSG_WRITE_REQ,            //!< GATT write request
    QL_BLE_GATT_MSG_ATT_INFO_REQ,         //!< GATT att information request
    QL_BLE_GATT_MSG_NTF_REQ,              //!< GATT notification received
    QL_BLE_GATT_MSG_IND_REQ,              //!< GATT indication received
    QL_BLE_GATT_MSG_READ_IND,             //!< GATT read response received
    QL_BLE_GATT_MSG_CMP_EVT,              //!< GATT message complete event
    QL_BLE_GATT_MSG_LINK_CREATE,          //!< A Link is established
    QL_BLE_GATT_MSG_LINK_LOST,            //!< A Link is lost
    QL_BLE_GATT_MSG_DISC_SVC,             //!< Discovery All Service
    QL_BLE_GATT_MSG_DISC_SVC_INC,         //!< Discovery Included Service
    QL_BLE_GATT_MSG_DISC_CHAR,            //!< Discovery Specific Characteristic
    QL_BLE_GATT_MSG_DISC_CHAR_DESC,       //!< Discovery Specific Descriptorsr
    QL_BLE_GATT_MSG_HANDLE_ERROR = 0x80,  //!< Application cannot deal message correctly, error code is stored in gatt_msg_t->op->status
}ql_ble_gatt_msg_evt_t;


/// @brief GATT characteristic properties
typedef enum 
{
    QL_BLE_GATT_PROP_BROADCAST    = 0x01, 
    QL_BLE_GATT_PROP_READ         = 0x02,
    QL_BLE_GATT_PROP_WRITE_CMD    = 0x04, 
    QL_BLE_GATT_PROP_WRITE        = 0x08, 
    QL_BLE_GATT_PROP_NOTIFY       = 0x10, 
    QL_BLE_GATT_PROP_INDICATE     = 0x20, 
    QL_BLE_GATT_PROP_WRITE_SIGNED = 0x40, 
    QL_BLE_GATT_PROP_EXTENDED     = 0x80, 
}ql_ble_gatt_prop_t;

//// @brief GATT operation type
typedef enum
{
    QL_BLE_GATT_OP_NONE,
    QL_BLE_GATT_OP_NOTIFY,                 //!< GATT notification operation
    QL_BLE_GATT_OP_INDICATION,             //!< GATT indication operation
    QL_BLE_GATT_OP_WRITE_REQ,              //!< GATT write request operation
    QL_BLE_GATT_OP_WRITE_CMD,              //!< GATT write command operation
    QL_BLE_GATT_OP_READ,                   //!< GATT read operation
    QL_BLE_GATT_OP_PEER_SVC_DISC_END,      //!< GATT peer device service discovery is ended
}ql_ble_gatt_operation_t;

/// @brief BLE pairing mode
typedef enum
{
  QL_BLE_PAIRING_MODE_NO_PAIRING    = 0x00,  //!< Pairing is not allowed
  QL_BLE_PAIRING_MODE_WAIT_FOR_REQ  = 0x01,  //!< Wait for a pairing request or slave security request
  QL_BLE_PAIRING_MODE_INITIATE      = 0x02,  //!< Don't wait, initiate a pairing request or slave security request
}ql_ble_pair_mode_t;


typedef enum
{
    QL_BLE_PHY_1MBPS  = 1,
    QL_BLE_PHY_2MBPS  = 2,
    QL_BLE_PHY_CODED  = 4,
}ql_ble_phy_t;

typedef enum
{
    /// Passive Scanning. No scanning PDUs shall be sent (default)
    QL_PASSIVE_SCANNING,

    /// Active scanning. Scanning PDUs may be sent
    QL_ACTIVE_SCANNING,
}ql_ble_scan_type_t;

typedef enum 
{
    ///Basic unfiltered scanning filter policy
    QL_BASIC_UNFILTER_SCAN_POLICY ,
    ///Basic filtered scanning filter policy
    QL_BASIC_FILTER_SCAN_POLICY,
    ///Extended unfiltered scanning filter policy
    QL_EXTENED_UNFILER_SCAN_POLICY,
    ///Extended filtered scanning filter policy
    QL_EXTENED_FILER_SCAN_POLICY,
}ql_ble_scan_filter_policy_t;

/**************************************************************************************************
* struct
**************************************************************************************************/
typedef struct
{
    uint8_t adv_type;/* 0x00   Connectable scannable undirected advertising                   
                        0x01   Directed advertising
                        0x02   Non Connectable advertising
                        0x04   Scan Response
                        0x08   Non Connectable Non Scan advertising
                        0x10   Scan Response of extended adv
                        0x14   Scan Response of extended scan response
                        0x20   Periodic adv
                      */
    uint8_t adv_addr_type;
    uint8_t adv_addr[6];
    uint8_t data_len;
    uint8_t data[256];
    int8_t  rssi;
}ql_ble_recv_adv_t; /* QL_BLE_REPORT_ADV_EVENT */

typedef struct
{
    uint8_t  conn_idx;
    uint16_t mtu;
}ql_ble_mtu_change_t; /* QL_BLE_MTU_CHANGE_EVENT */

typedef struct
{
    uint8_t  conn_idx;
    uint8_t  peer_addr_type;
    uint8_t  peer_addr[6];
    uint16_t con_interval;   //!< Connection interval Not supported yet.
    uint16_t con_latency;    //!< Slave latency  Not supported yet.
    uint16_t sup_to;         //!< Supervision timeout  Not supported yet.
    uint16_t mtu_value;
}ql_ble_conn_ind_t; /* QL_BLE_CONNECT_EVENT / QL_BLE_INIT_CONNECT_EVENT */

typedef struct
{
    uint8_t conn_idx;
    uint8_t reason;
}ql_ble_discon_ind_t; /* QL_BLE_DISCONNECT_EVENT */

typedef struct
{
    uint8_t  conn_idx;
    uint16_t con_interval;   //!< Connection interval
    uint16_t con_latency;    //!< Slave latency
    uint16_t sup_to;         //!< Supervision timeout*/

}ql_ble_conn_param_update_ind_t; /* QL_BLE_CONN_PARAM_UPDATE_EVENT */



typedef struct
{
    uint8_t  addr[6];
    uint8_t  addr_type;
}ql_ble_adv_mac_addr_t;

typedef struct
{
    
    ql_ble_addr_type_t own_addr_type;
    
    ql_adv_type_t adv_type;
   
    ql_ble_adv_channel_t chnl_map;
    /// Bit field value provided advertising properties (see enum \ref adv_prop_bf)
    ql_adv_prop_bf_t adv_prop;
    /// Minimum advertising interval (in unit of 625us). Must be greater than or equal to 20ms
    uint32_t adv_intv_min;
    /// Maximum advertising interval (in unit of 625us). Must be greater than or equal to 20ms
    uint32_t adv_intv_max;
    /// Indicate on which PHY primary advertising has to be performed (see enum \ref phy_type_le)
    /// Note that LE 2M PHY is not allowed and that legacy advertising only support LE 1M PHY
    ql_ble_phy_t prim_phy;
    /// Indicate on which PHY secondary advertising has to be performed (see enum \ref phy_type_le)
    ql_ble_phy_t second_phy;
}ql_ble_adv_param_t;



typedef struct
{
   
    ql_ble_addr_type_t addr_type;//
    /// on which the advertising packets should be received:  LE 1M=1 / LE CODED=4 / LE 1M and LE CODED=5
    ql_ble_phy_t scan_phy;
    /// Scan interval (in unit of 625us). Must be greater than or equal to 2.5ms
    uint16_t scan_intv;
    /// Scan window (in unit of 625us). Must be greater than or equal to 2.5ms
    uint16_t scan_wd;
    ql_ble_scan_type_t  scan_type; 
    ql_ble_scan_filter_policy_t scan_filter;
}ql_ble_scan_param_t;

typedef struct
{
	uint8_t  uuid[16];
	uint16_t info;
	uint16_t ext_info;
    uint16_t max_size;
    
    //add below service not empty
    uint16_t value_len;
    ///pointer to value if QL_BLE_PERM_SET(RI, ENABLE) not set and QL_BLE_PERM_SET(VALUE_INCL, ENABLE) set
    void *p_value_context;

}ql_ble_attm_desc_t;

typedef struct 
{
	uint16_t prf_task_id;       //Service idx
	uint8_t  uuid[16];          //Service uuid
	uint8_t  att_db_nb;         //Number of db
	uint16_t start_hdl;         //Start handler, 0 means autoalloc
	ql_ble_attm_desc_t* att_db; //Attribute database
	uint8_t svc_perm;           //Service config
}ql_ble_gatt_service_t;


 typedef struct 
{
    uint8_t  uuid_len;     //Service UUID Length
    uint8_t  uuid[16];     //Service UUID 
    uint16_t start_hdl;    //Service start handle
    uint16_t end_hdl;      //Service end handle
}ql_ble_gatt_svc_disc_s; //QL_BLE_GATT_MSG_DISC_SVC 

typedef struct 
{
    uint8_t  uuid_len;     //Include service UUID Length
    uint8_t  uuid[16];     //Include service UUID
    uint16_t start_hdl;    //Include service start handle
    uint16_t end_hdl;      //Include service end handle
}ql_ble_gatt_svc_inc_s;  //QL_BLE_GATT_MSG_DISC_SVC_INC 

typedef struct
{
    uint8_t  uuid_len;      //Charcateristic UUID length
    uint8_t  uuid[16];      //Charcateristic UUID 
    uint16   char_handle;   //Charcateristic handle
    uint16_t handle;        //Value handle 
    ql_ble_gatt_prop_t  prop; 

}ql_ble_gatt_char_disc_s; // QL_BLE_GATT_MSG_DISC_CHAR    

typedef struct
{
    uint8_t  uuid_len;     
    uint8_t  uuid[16];    
    uint16_t handle;     
}ql_ble_gatt_desc_disc_s; // QL_BLE_GATT_MSG_DISC_CHAR_DESC    

typedef struct
{
    uint16_t len;  //Ble Data Len 
    uint8_t *data; //Ble Data Pointer
} ql_ble_data_t;

typedef struct
{
    uint8_t         svc_id;     //!< service id of this message
    uint16_t        att_idx;    //!< Attribute index of in the service table
    uint16_t        char_handle;//!< Specify one characteristic handle  
    ql_ble_data_t   data;       //!< Report Data
} ql_ble_gatt_data_report;

typedef struct
{
    ql_ble_gatt_operation_t operation; //!< GATT request type
    uint8_t status;                  //!< Status of the request
    void * arg;                      //!< Parameter pointer
}ql_ble_gatt_op_cmp_t;

typedef struct
{
    ql_ble_gatt_msg_evt_t msg_evt;  //!< The event that message come with
    uint8_t               conn_idx; //!< Connection index
    union
    {
        ql_ble_gatt_data_report report;    //!< GATT message, length, data pointer
        ql_ble_gatt_op_cmp_t    op;        //!< GATT operation, read, write, notification, indication
        ql_ble_gatt_svc_disc_s  svc_disc;  //valid when msg_evt == QL_BLE_GATT_MSG_DISC_SVC
        ql_ble_gatt_svc_inc_s   svc_inc;   //valid when msg_evt == QL_BLE_GATT_MSG_DISC_SVC_INC
        ql_ble_gatt_char_disc_s char_disc; //valid when msg_evt == QL_BLE_GATT_MSG_DISC_CHAR
        ql_ble_gatt_desc_disc_s desc_disc; //valid when msg_evt == QL_BLE_GATT_MSG_DISC_CHAR_DESC
    } param;
}ql_ble_gatt_msg_t; 

typedef void (*ql_ble_notice_cb)(ql_ble_notify_t notice, void *param);
typedef uint16_t (*ql_ble_gatt_msg_handler_t)(ql_ble_gatt_msg_t *p_msg);



/***************************************************************************************************/
/****************************************DM_BLE*****************************************************/
/***************************************************************************************************/
typedef uint8_t ql_bd_addr_t[6];
typedef enum
{
    QL_GATT_CHAR_PROP_BIT_BROADCAST =    (1 << 0),       /* 0x01 */
    QL_GATT_CHAR_PROP_BIT_READ =         (1 << 1),       /* 0x02 */
    QL_GATT_CHAR_PROP_BIT_WRITE_NR =     (1 << 2),       /* 0x04 */
    QL_GATT_CHAR_PROP_BIT_WRITE =        (1 << 3),       /* 0x08 */
    QL_GATT_CHAR_PROP_BIT_NOTIFY =       (1 << 4),       /* 0x10 */
    QL_GATT_CHAR_PROP_BIT_INDICATE =     (1 << 5),       /* 0x20 */
    QL_GATT_CHAR_PROP_BIT_AUTH =         (1 << 6),       /* 0x40 */
    QL_GATT_CHAR_PROP_BIT_EXT_PROP =     (1 << 7),       /* 0x80 */
} ql_gatt_char_prop_enum_t;

typedef enum
{
    QL_GATT_PERM_READ =                  (1 << 0),
    QL_GATT_PERM_READ_ENCRYPTED =        (1 << 1),
    QL_GATT_PERM_READ_ENC_MITM =         (1 << 2),
    QL_GATT_PERM_WRITE =                 (1 << 4),
    QL_GATT_PERM_WRITE_ENCRYPTED =       (1 << 5),
    QL_GATT_PERM_WRITE_ENC_MITM =        (1 << 6),
   
} ql_gatt_perm_enum_t;


/// GAP BLE callback event type
typedef enum
{
    //BLE_42_FEATURE_SUPPORT
    QL_BLE_GAP_ADV_DATA_SET_COMPLETE_EVT        = 0,       /*!< When advertising data set complete, the event comes */
    QL_BLE_GAP_SCAN_RSP_DATA_SET_COMPLETE_EVT,             /*!< When scan response data set complete, the event comes */
    QL_BLE_GAP_SCAN_PARAM_SET_COMPLETE_EVT,                /*!< When scan parameters set complete, the event comes */
    QL_BLE_GAP_SCAN_RESULT_EVT,                            /*!< When one scan result ready, the event comes each time */
    QL_BLE_GAP_ADV_DATA_RAW_SET_COMPLETE_EVT,              /*!< When raw advertising data set complete, the event comes */
    QL_BLE_GAP_SCAN_RSP_DATA_RAW_SET_COMPLETE_EVT,         /*!< When raw advertising data set complete, the event comes */
    QL_BLE_GAP_ADV_START_COMPLETE_EVT,                     /*!< When start advertising complete, the event comes */
    QL_BLE_GAP_SCAN_START_COMPLETE_EVT,                    /*!< When start scan complete, the event comes */
    //BLE_INCLUDED
    QL_BLE_GAP_AUTH_CMPL_EVT = 8,                          /*!< Authentication complete indication, param is QL_ble_sec_t. */
    QL_BLE_GAP_KEY_EVT,                                    /*!< BLE key event for peer device keys, param is QL_ble_sec_t */
    QL_BLE_GAP_SEC_REQ_EVT,                                /*!< BLE security request, param is QL_ble_sec_t. */
    QL_BLE_GAP_PASSKEY_NOTIF_EVT,                          /*!< passkey notification event, param is QL_ble_sec_t*/
    QL_BLE_GAP_PASSKEY_REQ_EVT,                            /*!< passkey request event, param is QL_ble_sec_t */
    QL_BLE_GAP_OOB_REQ_EVT,                                /*!< OOB request event, param is QL_ble_sec_t */
    QL_BLE_GAP_LOCAL_IR_EVT,                               /*!< BLE local IR (Encryption Root value used to generate identity resolving key) event */
    QL_BLE_GAP_LOCAL_ER_EVT,                               /*!< BLE local ER (identity Root 128-bit random static value used to generate Long Term Key) event */

    QL_BLE_GAP_NC_REQ_EVT,                                 /*!< Numeric Comparison request event, param is QL_ble_sec_t */


    QL_BLE_GAP_BOND_KEY_REQ_EVT,                           /*!< the mapping relation of param.ble_key.key_type is : when QL_LE_KEY_LENC,
                                                                app need reply QL_LE_KEY_LENC with QL_ble_pair_key_reply according compare param.ble_key.lenc_key */
    QL_BLE_GAP_BOND_KEY_GENERATE_EVT,                      /*!< app layer should save to storage for next power on. */
    QL_BLE_GAP_BOND_DEV_LIST_OPERATEION_COMPLETE_EVT,


    //BLE_42_FEATURE_SUPPORT
    QL_BLE_GAP_ADV_STOP_COMPLETE_EVT,                      /*!< When stop adv complete, the event comes */
    QL_BLE_GAP_SCAN_STOP_COMPLETE_EVT,                     /*!< When stop scan complete, the event comes */
    //BLE_INCLUDED
    QL_BLE_GAP_SET_STATIC_RAND_ADDR_EVT,                   /*!< When set the static rand address complete, the event comes */
    QL_BLE_GAP_UPDATE_CONN_PARAMS_EVT,                     /*!< When update connection parameters complete, the event comes */
    QL_BLE_GAP_SET_PKT_LENGTH_COMPLETE_EVT,                /*!< When set pkt length complete, the event comes */
    QL_BLE_GAP_SET_LOCAL_PRIVACY_COMPLETE_EVT,             /*!< When  Enable/disable privacy on the local device complete, the event comes */
    QL_BLE_GAP_READ_RSSI_COMPLETE_EVT,                     /*!< When read the rssi complete, the event comes */
    QL_BLE_GAP_UPDATE_WHITELIST_COMPLETE_EVT,              /*!< When add or remove whitelist complete, the event comes */
    //BLE_42_FEATURE_SUPPORT
    QL_BLE_GAP_UPDATE_DUPLICATE_EXCEPTIONAL_LIST_COMPLETE_EVT,  /*!< When update duplicate exceptional list complete, the event comes */
    //BLE_INCLUDED
    QL_BLE_GAP_SET_CHANNELS_COMPLETE_EVT,                           /*!< When setting BLE channels complete, the event comes */
    //BLE_50_FEATURE_SUPPORT
    QL_BLE_GAP_READ_PHY_COMPLETE_EVT,                           /*!< when reading phy complete, this event comes */
    QL_BLE_GAP_SET_PREFERRED_DEFAULT_PHY_COMPLETE_EVT,          /*!< when preferred default phy complete, this event comes */
    QL_BLE_GAP_SET_PREFERRED_PHY_COMPLETE_EVT,                  /*!< when preferred phy complete , this event comes */
    QL_BLE_GAP_EXT_ADV_SET_RAND_ADDR_COMPLETE_EVT,              /*!< when extended set random address complete, the event comes */
    QL_BLE_GAP_EXT_ADV_PARAMS_SET_COMPLETE_EVT,                 /*!< when extended advertising parameter complete, the event comes */
    QL_BLE_GAP_EXT_ADV_DATA_SET_COMPLETE_EVT,                   /*!< when extended advertising data complete, the event comes */
    QL_BLE_GAP_EXT_SCAN_RSP_DATA_SET_COMPLETE_EVT,              /*!< when extended scan response data complete, the event comes */
    QL_BLE_GAP_EXT_ADV_DATA_RAW_SET_COMPLETE_EVT,               /*!< when raw extended advertising data complete, the event comes */
    QL_BLE_GAP_EXT_SCAN_RSP_DATA_RAW_SET_COMPLETE_EVT,          /*!< when raw extended scan response data complete, the event comes */
    QL_BLE_GAP_EXT_ADV_START_COMPLETE_EVT,                      /*!< when extended advertising start complete, the event comes */
    QL_BLE_GAP_EXT_ADV_STOP_COMPLETE_EVT,                       /*!< when extended advertising stop complete, the event comes */
    QL_BLE_GAP_EXT_ADV_SET_REMOVE_COMPLETE_EVT,                 /*!< when extended advertising set remove complete, the event comes */
    QL_BLE_GAP_EXT_ADV_SET_CLEAR_COMPLETE_EVT,                  /*!< when extended advertising set clear complete, the event comes */
    QL_BLE_GAP_PERIODIC_ADV_SET_PARAMS_COMPLETE_EVT,            /*!< when periodic advertising parameter complete, the event comes */
    QL_BLE_GAP_PERIODIC_ADV_DATA_SET_COMPLETE_EVT,              /*!< when periodic advertising data complete, the event comes */
    QL_BLE_GAP_PERIODIC_ADV_START_COMPLETE_EVT,                 /*!< when periodic advertising start complete, the event comes */
    QL_BLE_GAP_PERIODIC_ADV_STOP_COMPLETE_EVT,                  /*!< when periodic advertising stop complete, the event comes */
    QL_BLE_GAP_PERIODIC_ADV_CREATE_SYNC_COMPLETE_EVT,           /*!< when periodic advertising create sync complete, the event comes */
    QL_BLE_GAP_PERIODIC_ADV_SYNC_CANCEL_COMPLETE_EVT,           /*!< when extended advertising sync cancel complete, the event comes */
    QL_BLE_GAP_PERIODIC_ADV_SYNC_TERMINATE_COMPLETE_EVT,        /*!< when extended advertising sync terminate complete, the event comes */
    QL_BLE_GAP_PERIODIC_ADV_ADD_DEV_COMPLETE_EVT,               /*!< when extended advertising add device complete , the event comes */
    QL_BLE_GAP_PERIODIC_ADV_REMOVE_DEV_COMPLETE_EVT,            /*!< when extended advertising remove device complete, the event comes */
    QL_BLE_GAP_PERIODIC_ADV_CLEAR_DEV_COMPLETE_EVT,             /*!< when extended advertising clear device, the event comes */
    QL_BLE_GAP_EXT_SCAN_PARAMS_SET_COMPLETE_EVT,                /*!< when extended scan parameter complete, the event comes */
    QL_BLE_GAP_EXT_SCAN_START_COMPLETE_EVT,                     /*!< when extended scan start complete, the event comes */
    QL_BLE_GAP_EXT_SCAN_STOP_COMPLETE_EVT,                      /*!< when extended scan stop complete, the event comes */
    QL_BLE_GAP_PREFER_EXT_CONN_PARAMS_SET_COMPLETE_EVT,         /*!< when extended prefer connection parameter set complete, the event comes */
    QL_BLE_GAP_PHY_UPDATE_COMPLETE_EVT,                         /*!< when ble phy update complete, the event comes */
    QL_BLE_GAP_EXT_ADV_REPORT_EVT,                              /*!< when extended advertising report complete, the event comes */
    QL_BLE_GAP_SCAN_TIMEOUT_EVT,                                /*!< when scan timeout complete, the event comes */
    QL_BLE_GAP_ADV_TERMINATED_EVT,                              /*!< when advertising terminate data complete, the event comes */
    QL_BLE_GAP_SCAN_REQ_RECEIVED_EVT,                           /*!< when scan req received complete, the event comes */
    QL_BLE_GAP_CHANNEL_SELECT_ALGORITHM_EVT,                    /*!< when channel select algorithm complete, the event comes */
    QL_BLE_GAP_PERIODIC_ADV_REPORT_EVT,                         /*!< when periodic report advertising complete, the event comes */
    QL_BLE_GAP_PERIODIC_ADV_SYNC_LOST_EVT,                      /*!< when periodic advertising sync lost complete, the event comes */
    QL_BLE_GAP_PERIODIC_ADV_SYNC_ESTAB_EVT,                     /*!< when periodic advertising sync establish complete, the event comes */

    QL_BLE_GAP_CONNECT_COMPLETE_EVT,                            /*!< when ble connection complete, the event comes */
    QL_BLE_GAP_DISCONNECT_COMPLETE_EVT,                         /*!< when ble disconnect complete, the event comes */
    QL_BLE_GAP_CONNECT_CANCEL_EVT,                              /*!< when ble connect cancel complete, the event comes */
    QL_BLE_GAP_UPDATE_CONN_PARAMS_REQ_EVT,                      /*!< when peer req update param, the event comes */
    QL_BLE_GAP_SET_SECURITY_PARAMS_COMPLETE_EVT,                /*!< when set security params complete, the event comes */
    QL_BLE_GAP_GENERATE_RPA_COMPLETE_EVT,                       /*!< when generate rpa complete, the event comes */

    QL_BLE_GAP_EVT_MAX,                                         /*!< when maximum advertising event complete, the event comes */
} ql_ble_gap_cb_event_t;

typedef enum {
    QL_BT_STATUS_SUCCESS                         = 0,
    QL_BT_STATUS_UNKNOWN_HCI_COMMAND             = 0x01,
    QL_BT_STATUS_UNKNOWN_CONNECTION_ID           = 0x02,
    QL_BT_STATUS_HARDWARE_FAILURE                = 0x03,
    QL_BT_STATUS_PAGE_TIMEOUT                    = 0x04,
    QL_BT_STATUS_AUTH_FAILURE                    = 0x05,
    QL_BT_STATUS_PIN_MISSING                     = 0x06,
    QL_BT_STATUS_MEMORY_CAPA_EXCEED              = 0x07,
    QL_BT_STATUS_CON_TIMEOUT                     = 0x08,
    QL_BT_STATUS_CON_LIMIT_EXCEED                = 0x09,
    QL_BT_STATUS_SYNC_CON_LIMIT_DEV_EXCEED       = 0x0A,
    QL_BT_STATUS_CON_ALREADY_EXISTS              = 0x0B,
    QL_BT_STATUS_COMMAND_DISALLOWED              = 0x0C,
    QL_BT_STATUS_CONN_REJ_LIMITED_RESOURCES      = 0x0D,
    QL_BT_STATUS_CONN_REJ_SECURITY_REASONS       = 0x0E,
    QL_BT_STATUS_CONN_REJ_UNACCEPTABLE_BDADDR    = 0x0F,
    QL_BT_STATUS_CONN_ACCEPT_TIMEOUT_EXCEED      = 0x10,
    QL_BT_STATUS_UNSUPPORTED                     = 0x11,
    QL_BT_STATUS_INVALID_HCI_PARAM               = 0x12,
    QL_BT_STATUS_REMOTE_USER_TERM_CON            = 0x13,
    QL_BT_STATUS_REMOTE_DEV_TERM_LOW_RESOURCES   = 0x14,
    QL_BT_STATUS_REMOTE_DEV_POWER_OFF            = 0x15,
    QL_BT_STATUS_CON_TERM_BY_LOCAL_HOST          = 0x16,
    QL_BT_STATUS_REPEATED_ATTEMPTS               = 0x17,
    QL_BT_STATUS_PAIRING_NOT_ALLOWED             = 0x18,
    QL_BT_STATUS_UNKNOWN_LMP_PDU                 = 0x19,
    QL_BT_STATUS_UNSUPPORTED_REMOTE_FEATURE      = 0x1A,
    QL_BT_STATUS_SCO_OFFSET_REJECTED             = 0x1B,
    QL_BT_STATUS_SCO_INTERVAL_REJECTED           = 0x1C,
    QL_BT_STATUS_SCO_AIR_MODE_REJECTED           = 0x1D,
    QL_BT_STATUS_INVALID_LMP_PARAM               = 0x1E,
    QL_BT_STATUS_UNSPECIFIED_ERROR               = 0x1F,
    QL_BT_STATUS_UNSUPPORTED_LMP_PARAM_VALUE     = 0x20,
    QL_BT_STATUS_ROLE_CHANGE_NOT_ALLOWED         = 0x21,
    QL_BT_STATUS_LMP_RSP_TIMEOUT                 = 0x22,
    QL_BT_STATUS_LMP_COLLISION                   = 0x23,
    QL_BT_STATUS_LMP_PDU_NOT_ALLOWED             = 0x24,
    QL_BT_STATUS_ENC_MODE_NOT_ACCEPT             = 0x25,
    QL_BT_STATUS_LINK_KEY_CANT_CHANGE            = 0x26,
    QL_BT_STATUS_QOS_NOT_SUPPORTED               = 0x27,
    QL_BT_STATUS_INSTANT_PASSED                  = 0x28,
    QL_BT_STATUS_PAIRING_WITH_UNIT_KEY_NOT_SUP   = 0x29,
    QL_BT_STATUS_DIFF_TRANSACTION_COLLISION      = 0x2A,
    QL_BT_STATUS_QOS_UNACCEPTABLE_PARAM          = 0x2C,
    QL_BT_STATUS_QOS_REJECTED                    = 0x2D,
    QL_BT_STATUS_CHANNEL_CLASS_NOT_SUP           = 0x2E,
    QL_BT_STATUS_INSUFFICIENT_SECURITY           = 0x2F,
    QL_BT_STATUS_PARAM_OUT_OF_MAND_RANGE         = 0x30,
    QL_BT_STATUS_ROLE_SWITCH_PEND                = 0x32, /* LM_ROLE_SWITCH_PENDING               */
    QL_BT_STATUS_RESERVED_SLOT_VIOLATION         = 0x34, /* LM_RESERVED_SLOT_VIOLATION           */
    QL_BT_STATUS_ROLE_SWITCH_FAIL                = 0x35, /* LM_ROLE_SWITCH_FAILED                */
    QL_BT_STATUS_EIR_TOO_LARGE                   = 0x36, /* LM_EXTENDED_INQUIRY_RESPONSE_TOO_LARGE */
    QL_BT_STATUS_SP_NOT_SUPPORTED_HOST           = 0x37,
    QL_BT_STATUS_HOST_BUSY_PAIRING               = 0x38,
    QL_BT_STATUS_CONTROLLER_BUSY                 = 0x3A,
    QL_BT_STATUS_UNACCEPTABLE_CONN_PARAM         = 0x3B,
    QL_BT_STATUS_ADV_TO                          = 0x3C,
    QL_BT_STATUS_TERMINATED_MIC_FAILURE          = 0x3D,
    QL_BT_STATUS_CONN_FAILED_TO_BE_EST           = 0x3E,
    QL_BT_STATUS_CCA_REJ_USE_CLOCK_DRAG          = 0x40,
    QL_BT_STATUS_TYPE0_SUBMAP_NOT_DEFINED        = 0x41,
    QL_BT_STATUS_UNKNOWN_ADVERTISING_ID          = 0x42,
    QL_BT_STATUS_LIMIT_REACHED                   = 0x43,
    QL_BT_STATUS_OPERATION_CANCELED_BY_HOST      = 0x44,
    QL_BT_STATUS_PKT_TOO_LONG                    = 0x45,
    QL_BT_STATUS_TOO_LATE                        = 0x46,
    QL_BT_STATUS_TOO_EARLY                       = 0x47,

    QL_BT_STATUS_UNDEFINED                       = 0xFF,
} ql_bt_status_t;

typedef enum {
    QL_BLE_ADDR_TYPE_PUBLIC        = 0x00,
    QL_BLE_ADDR_TYPE_RANDOM        = 0x01,

    /// when used with own addr, below means rpa effort, otherwise public
    /// when used with peer addr, below doesn't used
    QL_BLE_ADDR_TYPE_RPA_PUBLIC    = 0x02,

    /// when used with own addr, below means rpa effort, otherwise random
    /// when used with peer addr, below doesn't used
    QL_BLE_ADDR_TYPE_RPA_RANDOM    = 0x03,
} ql_dm_ble_addr_type_t;


typedef enum
{
    QL_BLE_GAP_SET_EXT_ADV_PROP_NONCONN_NONSCANNABLE_UNDIRECTED     = (0 << 0), /*!< Non-Connectable and Non-Scannable Undirected advertising */
    QL_BLE_GAP_SET_EXT_ADV_PROP_CONNECTABLE                         = (1 << 0), /*!< Connectable advertising */
    QL_BLE_GAP_SET_EXT_ADV_PROP_SCANNABLE                           = (1 << 1), /*!< Scannable advertising */
    QL_BLE_GAP_SET_EXT_ADV_PROP_DIRECTED                            = (1 << 2), /*!< Directed advertising */
    QL_BLE_GAP_SET_EXT_ADV_PROP_HD_DIRECTED                         = (1 << 3), /*!< High Duty Cycle Directed Connectable advertising (<= 3.75 ms Advertising Interval) */
    QL_BLE_GAP_SET_EXT_ADV_PROP_LEGACY                              = (1 << 4), /*!< Use legacy advertising PDUs */
    QL_BLE_GAP_SET_EXT_ADV_PROP_ANON_ADV                            = (1 << 5), /*!< Omit advertiser's address from all PDUs ("anonymous advertising") */
    QL_BLE_GAP_SET_EXT_ADV_PROP_INCLUDE_TX_PWR                      = (1 << 6), /*!< Include TxPower in the extended header of the advertising PDU */
    QL_BLE_GAP_SET_EXT_ADV_PROP_MASK                                = (0x7F),   /*!< Reserved for future use */
} ql_ble_gap_set_ext_adv_prop_t;
/*!<  If extended advertising PDU types are being used (bit 4 = 0) then:
    The advertisement shall not be both connectable and scannable.
    High duty cycle directed connectable advertising (<= 3.75 ms advertising interval) shall not be used (bit 3 = 0)
*/
/*!< ADV_IND */
#define QL_BLE_GAP_SET_EXT_ADV_PROP_LEGACY_IND        (QL_BLE_GAP_SET_EXT_ADV_PROP_LEGACY |\
                                                       QL_BLE_GAP_SET_EXT_ADV_PROP_CONNECTABLE |\
                                                       QL_BLE_GAP_SET_EXT_ADV_PROP_SCANNABLE)

/**
* @brief ext adv parameters
*/
typedef struct
{
    uint16_t type;   /*!< ext adv type */
    uint32_t interval_min;              /*!< ext adv minimum interval */
    uint32_t interval_max;              /*!< ext adv maximum interval */
    ql_ble_adv_channel_t channel_map;  /*!< ext adv channel map */
    ql_dm_ble_addr_type_t own_addr_type;  /*!< ext adv own address type */
    ql_dm_ble_addr_type_t peer_addr_type; /*!< ext adv peer address type, only BLE_ADDR_TYPE_PUBLIC and BLE_ADDR_TYPE_RANDOM is valid */
    ql_bd_addr_t peer_addr;            /*!< ext adv peer address */
    ql_ble_adv_filter_t filter_policy; /*!< ext adv filter policy */
    int8_t tx_power;                    /*!< ext adv tx power */
    uint8_t primary_phy;  /*!< ext adv primary phy */
    uint8_t max_skip;                   /*!< ext adv maximum skip */
    uint8_t secondary_phy;    /*!< ext adv secondary phy */
    uint8_t sid;                        /*!< ext adv sid */
    bool scan_req_notif;                /*!< ext adv scan request event notify */
} ql_ble_gap_ext_adv_params_t;

typedef struct
{
    // uint8_t props;
    // uint8_t legacy_event_type;
    uint8_t event_type;              /*!< extend advertising type */
    uint8_t addr_type;                              /*!< extend advertising address type */
    ql_bd_addr_t addr;                             /*!< extend advertising address */
    uint8_t primary_phy;              /*!< extend advertising primary phy */
    uint8_t secondly_phy;                 /*!< extend advertising secondary phy */
    uint8_t sid;                                    /*!< extend advertising sid */
    uint8_t tx_power;                               /*!< extend advertising tx power */
    int8_t rssi;                                    /*!< extend advertising rssi */
    uint16_t per_adv_interval;                      /*!< periodic advertising interval */
    uint8_t dir_addr_type;                          /*!< direct address type */
    ql_bd_addr_t dir_addr;                         /*!< direct address */
    uint8_t data_status;  /*!< data type */
    uint8_t adv_data_len;                           /*!< extend advertising data length */
    uint8_t adv_data[251];                          /*!< extend advertising data */
} ql_ble_gap_ext_adv_reprot_t;

/// Connection update parameters
typedef struct
{
    ql_bd_addr_t bda;                              /*!< Bluetooth device address */
    uint16_t min_int;                               /*!< Min connection interval */
    uint16_t max_int;                               /*!< Max connection interval */
    uint16_t latency;                               /*!< Slave latency for the connection in number of connection events. Range: 0x0000 to 0x01F3 */
    uint16_t timeout;                               /*!< Supervision timeout for the LE Link. Range: 0x000A to 0x0C80.
                                                      Mandatory Range: 0x000A to 0x0C80 Time = N * 10 msec
                                                      Time Range: 100 msec to 32 seconds */
} ql_ble_conn_update_params_t;

/**
 * @brief Gap callback parameters union
 */
typedef union
{
    // bk_ble_sec_t ble_security;                     /*!< ble gap security union type */
    // /**
    //  * @brief BK_BLE_GAP_SET_STATIC_RAND_ADDR_EVT
    //  */
    // struct ble_set_rand_cmpl_evt_param
    // {
    //     ql_bt_status_t status;                     /*!< Indicate set static rand address operation success status */
    // } set_rand_addr_cmpl;                           /*!< Event parameter of BK_BLE_GAP_SET_STATIC_RAND_ADDR_EVT */
    // /**
    //  * @brief BK_BLE_GAP_UPDATE_CONN_PARAMS_EVT
    //  */
    struct ql_ble_update_conn_params_evt_param
    {
        ql_bt_status_t status;                    /*!< Indicate update connection parameters success status */
        ql_bd_addr_t bda;                         /*!< Bluetooth device address */
        uint16_t min_int;                          /*!< Min connection interval */
        uint16_t max_int;                          /*!< Max connection interval */
        uint16_t latency;                          /*!< Slave latency for the connection in number of connection events. Range: 0x0000 to 0x01F3 */
        uint16_t conn_int;                         /*!< Current connection interval */
        uint16_t timeout;                          /*!< Supervision timeout for the LE Link. Range: 0x000A to 0x0C80.
                                                     Mandatory Range: 0x000A to 0x0C80 Time = N * 10 msec */
    } update_conn_params;                          /*!< Event parameter of BK_BLE_GAP_UPDATE_CONN_PARAMS_EVT */
    /**
     * @brief BK_BLE_GAP_SET_PKT_LENGTH_COMPLETE_EVT
     */
    // struct ble_pkt_data_length_cmpl_evt_param
    // {
    //     ql_bt_status_t status;                     /*!< Indicate the set pkt data length operation success status */
    //     bk_ble_pkt_data_length_params_t params;    /*!<  pkt data length value */
    // } pkt_data_length_cmpl;                          /*!< Event parameter of BK_BLE_GAP_SET_PKT_LENGTH_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_SET_LOCAL_PRIVACY_COMPLETE_EVT
     */
    // struct ble_local_privacy_cmpl_evt_param
    // {
    //     ql_bt_status_t status;                     /*!< Indicate the set local privacy operation success status */
    // } local_privacy_cmpl;                           /*!< Event parameter of BK_BLE_GAP_SET_LOCAL_PRIVACY_COMPLETE_EVT */


    /**
     * @brief BK_BLE_GAP_BOND_KEY_REQ_EVT
     */
    // struct ble_bond_dev_key_req_evt_param
    // {
    //     bk_ble_bond_key_req_t key_req;               /*!< bond device Structure */
    // } bond_key_req_evt;                            /*!< Event parameter of BK_BLE_GAP_BOND_KEY_REQ_EVT */

    /**
     * @brief BK_BLE_GAP_BOND_KEY_GENERATE_EVT
     */
    // struct ble_bond_dev_key_evt_param
    // {
    //     bk_ble_bond_dev_t bond_dev;               /*!< bond device Structure */
    // } bond_dev_key_generate_evt;                            /*!< Event parameter of BK_BLE_GAP_BOND_KEY_GENERATE_EVT */

    /**
     * @brief BK_BLE_GAP_BOND_DEV_LIST_OPERATEION_COMPLETE_EVT
     */
    // struct ble_bond_dev_list_evt_param
    // {
    //     ql_bt_status_t status;
    //     bk_gap_bond_dev_list_operation_t op;               /*!< operation id */
    // } bond_dev_list_op_cmpl;                            /*!< Event parameter of BK_BLE_GAP_BOND_DEV_LIST_OPERATEION_COMPLETE_EVT */

    /**
     * @brief BK_BLE_GAP_READ_RSSI_COMPLETE_EVT
     */
    // struct ble_read_rssi_cmpl_evt_param
    // {
    //     ql_bt_status_t status;                     /*!< Indicate the read adv tx power operation success status */
    //     int8_t rssi;                                /*!< The ble remote device rssi value, the range is from -127 to 20, the unit is dbm,
    //                                                      if the RSSI cannot be read, the RSSI metric shall be set to 127. */
    //     ql_bd_addr_t remote_addr;                  /*!< The remote device address */
    // } read_rssi_cmpl;                               /*!< Event parameter of BK_BLE_GAP_READ_RSSI_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_UPDATE_WHITELIST_COMPLETE_EVT
     */
    // struct ble_update_whitelist_cmpl_evt_param
    // {
    //     ql_bt_status_t status;                     /*!< Indicate the add or remove whitelist operation success status */
    //     bk_ble_wl_operation_t wl_operation;        /*!< The value is BK_BLE_WHITELIST_ADD if add address to whitelist operation success, BK_BLE_WHITELIST_REMOVE if remove address from the whitelist operation success */
    // } update_whitelist_cmpl;                        /*!< Event parameter of BK_BLE_GAP_UPDATE_WHITELIST_COMPLETE_EVT */
    // /**
    //  * @brief BK_BLE_GAP_SET_CHANNELS_COMPLETE_EVT
    //   */
    // struct ble_set_channels_cmpl_evt_param
    // {
    //     ql_bt_status_t status;                       /*!< BLE set channel status */
    // } ble_set_channels;                             /*!< Event parameter of BK_BLE_GAP_SET_CHANNELS_COMPLETE_EVT */

#if (BLE_50_FEATURE_SUPPORT == TRUE)
    /**
     * @brief BK_BLE_GAP_READ_PHY_COMPLETE_EVT
     */
    // struct ble_read_phy_cmpl_evt_param
    // {
    //     ql_bt_status_t status;                   /*!< read phy complete status */
    //     ql_bd_addr_t bda;                        /*!< read phy address */
    //     bk_ble_gap_phy_t tx_phy;                 /*!< tx phy type */
    //     bk_ble_gap_phy_t rx_phy;                 /*!< rx phy type */
    // } read_phy;                                   /*!< Event parameter of BK_BLE_GAP_READ_PHY_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_SET_PREFERRED_DEFAULT_PHY_COMPLETE_EVT
     */
    // struct ble_set_perf_def_phy_cmpl_evt_param
    // {
    //     ql_bt_status_t status;                     /*!< Indicate perf default phy set status */
    // } set_perf_def_phy;                             /*!< Event parameter of BK_BLE_GAP_SET_PREFERRED_DEFAULT_PHY_COMPLETE_EVT */
    // /**
    //  * @brief BK_BLE_GAP_SET_PREFERRED_PHY_COMPLETE_EVT
    //  */
    // struct ble_set_perf_phy_cmpl_evt_param
    // {
    //     ql_bt_status_t status;                     /*!< Indicate perf phy set status */
    // } set_perf_phy;                                 /*!< Event parameter of BK_BLE_GAP_SET_PREFERRED_PHY_COMPLETE_EVT */
    // /**
    //  * @brief BK_BLE_GAP_EXT_ADV_SET_RAND_ADDR_COMPLETE_EVT
    //  */
    // struct ble_adv_set_rand_addr_cmpl_evt_param
    // {
    //     ql_bt_status_t status;                      /*!< Indicate extend advertising random address set status */
    // } adv_set_rand_addr;                         /*!< Event parameter of BK_BLE_GAP_EXT_ADV_SET_RAND_ADDR_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_EXT_ADV_PARAMS_SET_COMPLETE_EVT
     */
    struct ql_ble_adv_params_set_cmpl_evt_param
    {
        ql_bt_status_t status;                     /*!< Indicate extend advertising parameters set status */
    } adv_params_set;                           /*!< Event parameter of BK_BLE_GAP_EXT_ADV_PARAMS_SET_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_EXT_ADV_DATA_SET_COMPLETE_EVT
     */
    struct ql_ble_adv_data_set_cmpl_evt_param
    {
        ql_bt_status_t status;                      /*!< Indicate extend advertising data set status */
    } adv_data_set;                              /*!< Event parameter of BK_BLE_GAP_EXT_ADV_DATA_SET_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_EXT_SCAN_RSP_DATA_SET_COMPLETE_EVT
     */
    struct ql_ble_adv_scan_rsp_set_cmpl_evt_param
    {
        ql_bt_status_t status;                      /*!< Indicate extend advertising scan response data set status */
    } scan_rsp_data_set;                                  /*!< Event parameter of BK_BLE_GAP_EXT_SCAN_RSP_DATA_SET_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_EXT_ADV_DATA_RAW_SET_COMPLETE_EVT
     */
    struct ql_ble_adv_data_raw_set_cmpl_evt_param
    {
        ql_bt_status_t status;                      /*!< Indicate extend advertising data set status */
    } adv_data_raw_set;                              /*!< Event parameter of BK_BLE_GAP_EXT_ADV_DATA_SET_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_EXT_SCAN_RSP_DATA_RAW_SET_COMPLETE_EVT
     */
    struct ql_ble_scan_rsp_data_raw_set_cmpl_evt_param
    {
        ql_bt_status_t status;                      /*!< Indicate extend advertising scan response data set status */
    } scan_rsp_data_raw_set;                                  /*!< Event parameter of BK_BLE_GAP_EXT_SCAN_RSP_DATA_RAW_SET_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_EXT_ADV_START_COMPLETE_EVT
     */
    struct ql_ble_adv_start_cmpl_evt_param
    {
        ql_bt_status_t status;                     /*!< Indicate advertising start operation success status */
    } adv_start;                                /*!< Event parameter of BK_BLE_GAP_EXT_ADV_START_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_EXT_ADV_STOP_COMPLETE_EVT
     */
    struct ql_ble_adv_stop_cmpl_evt_param
    {
        ql_bt_status_t status;                     /*!< Indicate advertising stop operation success status */
    } adv_stop;                                 /*!< Event parameter of BK_BLE_GAP_EXT_ADV_STOP_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_EXT_ADV_SET_REMOVE_COMPLETE_EVT
     */
    struct ql_ble_adv_set_remove_cmpl_evt_param
    {
        ql_bt_status_t status;                     /*!< Indicate advertising stop operation success status */
    } adv_remove;                               /*!< Event parameter of BK_BLE_GAP_ADV_SET_REMOVE_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_EXT_ADV_SET_CLEAR_COMPLETE_EVT
     */
    struct ql_ble_adv_set_clear_cmpl_evt_param
    {
        ql_bt_status_t status;                     /*!< Indicate advertising stop operation success status */
    } adv_clear;                                /*!< Event parameter of BK_BLE_GAP_ADV_SET_CLEAR_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_PERIODIC_ADV_SET_PARAMS_COMPLETE_EVT
     */
    // struct ble_periodic_adv_set_params_cmpl_param
    // {
    //     ql_bt_status_t status;                    /*!< Indicate periodic advertisingparameters set status */
    // } peroid_adv_set_params;                       /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_SET_PARAMS_COMPLETE_EVT */
    // /**
    //  * @brief BK_BLE_GAP_PERIODIC_ADV_DATA_SET_COMPLETE_EVT
    //  */
    // struct ble_periodic_adv_data_set_cmpl_param
    // {
    //     ql_bt_status_t status;                    /*!< Indicate periodic advertising data set status */
    // } period_adv_data_set;                         /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_DATA_SET_COMPLETE_EVT */
    // /**
    //  * @brief BK_BLE_GAP_PERIODIC_ADV_START_COMPLETE_EVT
    //  */
    // struct ble_periodic_adv_start_cmpl_param
    // {
    //     ql_bt_status_t status;                   /*!< Indicate periodic advertising start status */
    // } period_adv_start;                           /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_START_COMPLETE_EVT */
    // /**
    //  * @brief BK_BLE_GAP_PERIODIC_ADV_STOP_COMPLETE_EVT
    //  */
    // struct ble_periodic_adv_stop_cmpl_param
    // {
    //     ql_bt_status_t status;                  /*!< Indicate periodic advertising stop status */
    // } period_adv_stop;                           /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_STOP_COMPLETE_EVT */
    // /**
    //  * @brief BK_BLE_GAP_PERIODIC_ADV_CREATE_SYNC_COMPLETE_EVT
    //  */
    // struct ql_ble_period_adv_create_sync_cmpl_param
    // {
    //     ql_bt_status_t status;                  /*!< Indicate periodic advertising create sync status */
    // } period_adv_create_sync;                    /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_CREATE_SYNC_COMPLETE_EVT */
    // /**
    //  * @brief BK_BLE_GAP_PERIODIC_ADV_SYNC_CANCEL_COMPLETE_EVT
    //  */
    // struct ql_ble_period_adv_sync_cancel_cmpl_param
    // {
    //     ql_bt_status_t status;                  /*!< Indicate periodic advertising sync cancel status */
    // } period_adv_sync_cancel;                    /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_SYNC_CANCEL_COMPLETE_EVT */
    // /**
    // * @brief BK_BLE_GAP_PERIODIC_ADV_SYNC_TERMINATE_COMPLETE_EVT
    // */
    // struct ql_ble_period_adv_sync_terminate_cmpl_param
    // {
    //     ql_bt_status_t status;                  /*!< Indicate periodic advertising sync terminate status */
    // } period_adv_sync_term;                      /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_SYNC_TERMINATE_COMPLETE_EVT */
    // /**
    //  * @brief BK_BLE_GAP_PERIODIC_ADV_ADD_DEV_COMPLETE_EVT
    //  */
    // struct ql_ble_period_adv_add_dev_cmpl_param
    // {
    //     ql_bt_status_t status;                 /*!< Indicate periodic advertising device list add status */
    // } period_adv_add_dev;                       /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_ADD_DEV_COMPLETE_EVT */
    // /**
    //  * @brief BK_BLE_GAP_PERIODIC_ADV_REMOVE_DEV_COMPLETE_EVT
    //  */
    // struct ql_ble_period_adv_remove_dev_cmpl_param
    // {
    //     ql_bt_status_t status;                /*!< Indicate periodic advertising device list remove status */
    // } period_adv_remove_dev;                   /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_REMOVE_DEV_COMPLETE_EVT */
    // /**
    //  * @brief BK_BLE_GAP_PERIODIC_ADV_CLEAR_DEV_COMPLETE_EVT
    //  */
    // struct ql_ble_period_adv_clear_dev_cmpl_param
    // {
    //     ql_bt_status_t status;               /*!< Indicate periodic advertising device list clean status */
    // } period_adv_clear_dev;                   /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_CLEAR_DEV_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_SCAN_PARAMS_SET_COMPLETE_EVT
     */
    struct ql_ble_scan_params_set_cmpl_param
    {
        ql_bt_status_t status;              /*!< Indicate extend advertising parameters set status */
    } scan_params_set;                   /*!< Event parameter of BK_BLE_GAP_SCAN_PARAMS_SET_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_SCAN_START_COMPLETE_EVT
     */
    struct ql_ble_scan_start_cmpl_param
    {
        ql_bt_status_t status;             /*!< Indicate extend advertising start status */
    } scan_start;                       /*!< Event parameter of BK_BLE_GAP_SCAN_START_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_SCAN_STOP_COMPLETE_EVT
     */
    struct ql_ble_scan_stop_cmpl_param
    {
        ql_bt_status_t status;            /*!< Indicate extend advertising stop status */
    } scan_stop;                       /*!< Event parameter of BK_BLE_GAP_SCAN_STOP_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_PREFER_CONN_PARAMS_SET_COMPLETE_EVT
     */
    struct ql_ble_conn_params_set_cmpl_param
    {
        ql_bt_status_t status;            /*!< Indicate extend connection parameters set status */
    } conn_params_set;                 /*!< Event parameter of BK_BLE_GAP_PREFER_CONN_PARAMS_SET_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_ADV_TERMINATED_EVT
     */
    struct ql_ble_adv_terminate_param
    {
        uint8_t status;                   /*!< Indicate adv terminate status */
        /*  status 0x3c indicates that advertising for a fixed duration completed or,
            for directed advertising, that advertising completed without a connection
            being created;
            status 0x00 indicates that advertising successfully ended with a connection being created.
        */
        uint8_t adv_instance;           /*!< extend advertising handle */
        uint16_t conn_idx;              /*!< connection index */
        uint8_t completed_event;        /*!< the number of completed extend advertising events */
    } adv_terminate;                    /*!< Event parameter of BK_BLE_GAP_ADV_TERMINATED_EVT */
    /**
     * @brief BK_BLE_GAP_SCAN_REQ_RECEIVED_EVT
     */
    struct ql_ble_scan_req_received_param
    {
        uint8_t adv_instance;                /*!< extend advertising handle */
        ql_dm_ble_addr_type_t scan_addr_type;  /*!< scanner address type */
        ql_bd_addr_t scan_addr;             /*!< scanner address */
    } scan_req_received;                     /*!< Event parameter of BK_BLE_GAP_SCAN_REQ_RECEIVED_EVT */
    /**
     * @brief BK_BLE_GAP_CHANNEL_SELECT_ALGORITHM_EVT
     */
    struct ql_ble_channel_sel_alg_param
    {
        uint16_t conn_handle;              /*!< connection handle */
        uint8_t channel_sel_alg;           /*!< channel selection algorithm */
    } channel_sel_alg;                     /*!< Event parameter of BK_BLE_GAP_CHANNEL_SELECT_ALGORITHM_EVT */
    /**
     * @brief BK_BLE_GAP_PERIODIC_ADV_SYNC_LOST_EVT
     */
    struct ql_ble_periodic_adv_sync_lost_param
    {
        uint16_t sync_handle;                 /*!< sync handle */
    } periodic_adv_sync_lost;                 /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_SYNC_LOST_EVT */
    /**
     * @brief BK_BLE_GAP_PERIODIC_ADV_SYNC_ESTAB_EVT
     */
    struct ql_ble_periodic_adv_sync_estab_param
    {
        uint8_t status;                      /*!< periodic advertising sync status */
        uint16_t sync_handle;                /*!< periodic advertising sync handle */
        uint8_t sid;                         /*!< periodic advertising sid */
        ql_dm_ble_addr_type_t adv_addr_type;   /*!< periodic advertising address type */
        ql_bd_addr_t adv_addr;              /*!< periodic advertising address */
        uint8_t adv_phy;           /*!< periodic advertising phy type */
        uint16_t period_adv_interval;        /*!< periodic advertising interval */
        uint8_t adv_clk_accuracy;            /*!< periodic advertising clock accuracy */
    } periodic_adv_sync_estab;               /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_SYNC_ESTAB_EVT */
    /**
     * @brief BK_BLE_GAP_PHY_UPDATE_COMPLETE_EVT
     */
    struct ql_ble_phy_update_cmpl_param
    {
        ql_bt_status_t status;             /*!< phy update status */
        ql_bd_addr_t bda;                  /*!< address */
        uint8_t tx_phy;           /*!< tx phy type */
        uint8_t rx_phy;           /*!< rx phy type */
    } phy_update;                           /*!< Event parameter of BK_BLE_GAP_PHY_UPDATE_COMPLETE_EVT */
    /**
     * @brief BK_BLE_GAP_EXT_ADV_REPORT_EVT
     */
    struct ql_ble_ext_adv_report_param
    {
        ql_ble_gap_ext_adv_reprot_t params;   /*!< extend advertising report parameters */
    } ext_adv_report;                          /*!< Event parameter of BK_BLE_GAP_EXT_ADV_REPORT_EVT */
    /**
     * @brief BK_BLE_GAP_PERIODIC_ADV_REPORT_EVT
     */
    // struct ble_periodic_adv_report_param
    // {
    //     bk_ble_gap_periodic_adv_report_t params; /*!< periodic advertising report parameters */
    // } period_adv_report;                          /*!< Event parameter of BK_BLE_GAP_PERIODIC_ADV_REPORT_EVT */

    /**
     * @brief BK_BLE_GAP_CONNECT_COMPLETE_EVT
     */
    struct ql_ble_connect_complete_param
    {
        ql_bt_status_t status;
        ql_bd_addr_t remote_bda;       /*!< Remote bluetooth device address */
        ql_dm_ble_addr_type_t remote_bda_type;
        uint8_t link_role;              /*!< Link role : master role = 0  ; slave role = 1*/
        uint16_t conn_intv;
        uint16_t conn_latency;
        uint16_t supervision_timeout;
        uint16_t hci_handle;            /// hci handle, valid only when status == 0
    } connect_complete;                          /*!< Event parameter of BK_BLE_GAP_CONNECT_COMPLETE_EVT */

    /**
     * @brief BK_BLE_GAP_DISCONNECT_COMPLETE_EVT
     */
    struct ql_ble_disconnect_complete_param
    {
        ql_bt_status_t status;
        ql_bd_addr_t remote_bda;       /*!< Remote bluetooth device address */
        ql_dm_ble_addr_type_t remote_bda_type;
        uint8_t reason;
        uint16_t hci_handle;
    } disconnect_complete;                          /*!< Event parameter of BK_BLE_GAP_DISCONNECT_COMPLETE_EVT */

    /**
     * @brief BK_BLE_GAP_CONNECT_CANCEL_EVT
     */
    struct ql_ble_connect_cancel_param
    {
        ql_bt_status_t status;
    } connect_cancel;                          /*!< Event parameter of BK_BLE_GAP_CONNECT_CANCEL_EVT */

    /**
     * @brief BK_BLE_GAP_UPDATE_CONN_PARAMS_REQ_EVT
     */
    struct ql_ble_conntection_update_param_req
    {
        uint8_t can_modify;                 /*!< if true, param can be modify before accept*/
        ql_ble_conn_update_params_t param;
        uint8_t accept;
    } update_conn_param_req;                /*!< Event parameter of BK_BLE_GAP_UPDATE_CONN_PARAMS_REQ_EVT */


    /**
     * @brief BK_BLE_GAP_SET_SECURITY_PARAMS_COMPLETE_EVT
     */
    // struct ble_set_security_params_cmpl
    // {
    //     ql_bt_status_t status;
    //     bk_ble_sm_param_t param;
    // } set_security_params_cmpl;                /*!< Event parameter of BK_BLE_GAP_SET_SECURITY_PARAMS_COMPLETE_EVT */

    // /**
    //  * @brief BK_BLE_GAP_GENERATE_RPA_COMPLETE_EVT
    //  */
    // struct ble_generate_rpa_cmpl
    // {
    //     ql_bt_status_t status;
    //     ql_bd_addr_t             addr;
    //     bk_ble_addr_type_t       addr_type;
    // } generate_rpa_cmpl;                /*!< Event parameter of BK_BLE_GAP_GENERATE_RPA_COMPLETE_EVT */

#endif // #if (BLE_50_FEATURE_SUPPORT == TRUE)
} ql_ble_gap_cb_param_t;

typedef void (* ql_ble_gap_cb_t)(ql_ble_gap_cb_event_t event, ql_ble_gap_cb_param_t *param);

/// GATT Server callback function events
typedef enum
{
    QL_GATTS_REG_EVT                 = 0,       /*!< When register application id, the event comes */
    QL_GATTS_READ_EVT                = 1,       /*!< When gatt client request read operation, the event comes */
    QL_GATTS_WRITE_EVT               = 2,       /*!< When gatt client request write operation, the event comes */
    QL_GATTS_EXEC_WRITE_EVT          = 3,       /*!< When gatt client request execute write, the event comes */
    QL_GATTS_MTU_EVT                 = 4,       /*!< When set mtu complete, the event comes */
    QL_GATTS_CONF_EVT                = 5,       /*!< When receive confirm after send notify or indicate, the event comes */
    QL_GATTS_UNREG_EVT               = 6,       /*!< When unregister gatt_if, the event comes */
    QL_GATTS_CREATE_EVT              = 7,       /*!< When create service complete, the event comes */

    QL_GATTS_ADD_CHAR_EVT            = 9,       /*!< When add characteristic complete, the event comes */
    QL_GATTS_ADD_CHAR_DESCR_EVT      = 10,      /*!< When add descriptor complete, the event comes */

    QL_GATTS_START_EVT               = 12,      /*!< When start service complete, the event comes */
    QL_GATTS_STOP_EVT                = 13,      /*!< When stop service complete, the event comes */
    QL_GATTS_CONNECT_EVT             = 14,      /*!< When gatt client connect, the event comes */
    QL_GATTS_DISCONNECT_EVT          = 15,      /*!< When gatt client disconnect, the event comes */

    /* following is extra event */
    QL_GATTS_RESPONSE_EVT            = 21,      /*!< When gatt send write/read/error response complete, the event comes */
    QL_GATTS_CREAT_ATTR_TAB_EVT      = 22,      /*!< When gatt create table complete, the event comes */
    QL_GATTS_SET_ATTR_VAL_EVT        = 23,      /*!< When gatt set attr value complete, the event comes */
    QL_GATTS_SEND_SERVICE_CHANGE_EVT = 24,      /*!< When gatt send service change indication complete, the event comes */
} ql_gatts_cb_event_t;

typedef enum
{
    QL_GATT_CONN_UNKNOWN = 0,                      /*!< Gatt connection unknown */
} ql_gatt_conn_reason_t;

/**
 * @brief GATT success code and error codes
 */
typedef enum
{
    // bluetooth spec gatt err code
    QL_GATT_OK                     =   0x00,
    QL_GATT_INVALID_HANDLE         =   0x01,
    QL_GATT_READ_NOT_PERMIT        =   0x02,
    QL_GATT_WRITE_NOT_PERMIT       =   0x03,
    QL_GATT_INVALID_PDU            =   0x04,
    QL_GATT_INSUF_AUTHENTICATION   =   0x05,
    QL_GATT_REQ_NOT_SUPPORTED      =   0x06,
    QL_GATT_INVALID_OFFSET         =   0x07,
    QL_GATT_INSUF_AUTHORIZATION    =   0x08,
    QL_GATT_PREPARE_Q_FULL         =   0x09,
    QL_GATT_NOT_FOUND              =   0x0a,
    QL_GATT_NOT_LONG               =   0x0b,
    QL_GATT_INSUF_KEY_SIZE         =   0x0c,
    QL_GATT_INVALID_ATTR_LEN       =   0x0d,
    QL_GATT_ERR_UNLIKELY           =   0x0e,
    QL_GATT_INSUF_ENCRYPTION       =   0x0f,
    QL_GATT_UNSUPPORT_GRP_TYPE     =   0x10,
    QL_GATT_INSUF_RESOURCE         =   0x11,
    QL_GATT_DB_OUT_OF_SYNC         =   0x12,
    QL_GATT_PARAM_VAL_NOT_ALLOW    =   0x13,
    QL_GATT_WRITE_REQ_REJECT       =   0xfc,   /// Write Request Rejected
    QL_GATT_CCC_CFG_ERR            =   0xfd,   /// 0xFD Client Characteristic Configuration Descriptor Improperly Configured
    QL_GATT_PRC_IN_PROGRESS        =   0xfe,   /// 0xFE Procedure Already in progress
    QL_GATT_OUT_OF_RANGE           =   0xff,   /// 0xFF Attribute value out of range */

    // beken custom gatt err code
    QL_GATT_UNKNOWN_ERROR          =   0x0100, ///unknown err
} ql_gatt_status_t;

typedef struct
{
    uint16_t             interval;                         /*!< connection interval */
    uint16_t             latency;                          /*!< Slave latency for the connection in number of connection events. Range: 0x0000 to 0x01F3 */
    uint16_t             timeout;                          /*!< Supervision timeout for the LE Link. Range: 0x000A to 0x0C80.
                                                                Mandatory Range: 0x000A to 0x0C80 Time = N * 10 msec
                                                                Time Range: 100 msec to 32 seconds */
} ql_gatt_conn_params_t;

typedef struct {
#define QL_UUID_LEN_16     2
#define QL_UUID_LEN_32     4
#define QL_UUID_LEN_128    16
    uint16_t len;							/*!< UUID length, 16bit, 32bit or 128bit */
    union {
        uint16_t    uuid16;                 /*!< 16bit UUID */
        uint32_t    uuid32;                 /*!< 32bit UUID */
        uint8_t     uuid128[QL_UUID_LEN_128]; /*!< 128bit UUID */
    } uuid;									/*!< UUID */
} __attribute__((packed)) ql_bt_uuid_t;

/**
 * @brief Gatt server callback parameters union
 */
typedef union
{
    /**
     * @brief BK_GATTS_REG_EVT
     */
    struct ql_gatts_reg_evt_param
    {
        ql_gatt_status_t status;       /*!< Operation status */
        uint16_t app_id;                /*!< Application id which input in register API, not used now */
        uint8_t gatt_if;           /// gatt_if, only one will return now !!!
    } reg;                              /*!< Gatt server callback param of BK_GATTS_REG_EVT */

    /**
     * @brief BK_GATTS_READ_EVT
     */
    struct ql_gatts_read_evt_param
    {
        uint16_t conn_id;               /*!< Connection id */
        uint32_t trans_id;              /*!< Transaction id */
        ql_bd_addr_t bda;              /*!< The bluetooth device address which been read */
        uint16_t handle;                /*!< The attribute handle */
        uint16_t offset;                /*!< Offset of the value, if the value is too long */
        bool is_long;                   /*!< The value is too long or not */
        bool need_rsp;                  /*!< The read operation need to do response */
    } read;                             /*!< Gatt server callback param of BK_GATTS_READ_EVT */


    /**
     * @brief BK_GATTS_WRITE_EVT
     */
    struct ql_gatts_write_evt_param
    {
        uint16_t conn_id;               /*!< Connection id */
        uint32_t trans_id;              /*!< Transaction id */
        ql_bd_addr_t bda;              /*!< The bluetooth device address which been written */
        uint16_t handle;                /*!< The attribute handle */
        uint16_t offset;                /*!< Offset of the value, if the value is too long */
        bool need_rsp;                  /*!< The write operation need to do response */
        bool is_prep;                   /*!< This write operation is prepare write */
        uint16_t len;                   /*!< The write attribute value length */
        uint8_t *value;                 /*!< The write attribute value */
    } write;                            /*!< Gatt server callback param of BK_GATTS_WRITE_EVT */

    /**
     * @brief BK_GATTS_EXEC_WRITE_EVT
     */
    struct ql_gatts_exec_write_evt_param
    {
        uint16_t conn_id;               /*!< Connection id */
        uint32_t trans_id;              /*!< Transaction id */
        ql_bd_addr_t bda;              /*!< The bluetooth device address which been written */
#define QL_GATT_PREP_WRITE_CANCEL 0x00 /*!< Prepare write flag to indicate cancel prepare write */
#define QL_GATT_PREP_WRITE_EXEC   0x01 /*!< Prepare write flag to indicate execute prepare write */
        uint8_t exec_write_flag;        /*!< Execute write flag */
        bool need_rsp;                  /// The write operation need to do response
    } exec_write;                       /*!< Gatt server callback param of BK_GATTS_EXEC_WRITE_EVT */

    /**
     * @brief BK_GATTS_MTU_EVT
     */
    struct ql_gatts_mtu_evt_param
    {
        uint16_t conn_id;               /*!< Connection id */
        uint16_t mtu;                   /*!< MTU size */
    } mtu;                              /*!< Gatt server callback param of BK_GATTS_MTU_EVT */

    /**
     * @brief BK_GATTS_CONF_EVT
     */
    struct ql_gatts_conf_evt_param
    {
        ql_gatt_status_t status;       /*!< Operation status */
        uint16_t conn_id;               /*!< Connection id */
        uint16_t handle;                /*!< attribute handle. Not used when send indicate */
        uint16_t len;                   /*!< The indication or notification value length, len is valid when send notification or indication failed. Not used when indicate */
        uint8_t *value;                 /*!< The indication or notification value , value is valid when send notification or indication failed. Not used when indicate */
    } conf;                             /*!< Gatt server callback param of BK_GATTS_CONF_EVT (confirm) */

    /**
     * @brief BK_GATTS_UNREG_EVT
     */

    /**
     * @brief BK_GATTS_CREATE_EVT
     */
    // struct ql_gatts_create_evt_param
    // {
    //     ql_gatt_status_t status;       /*!< Operation status */
    //     uint16_t service_handle;        /*!< Service attribute handle */
    //     bk_gatt_srvc_id_t service_id;  /*!< Service id, include service uuid and other information */
    // } create;                           /*!< Gatt server callback param of BK_GATTS_CREATE_EVT */


    /**
     * @brief BK_GATTS_ADD_CHAR_EVT
     */
    // struct gatts_add_char_evt_param
    // {
    //     ql_gatt_status_t status;       /*!< Operation status */
    //     uint16_t attr_handle;           /*!< Characteristic attribute handle */
    //     uint16_t service_handle;        /*!< Service attribute handle */
    //     bk_bt_uuid_t char_uuid;        /*!< Characteristic uuid */
    // } add_char;                         /*!< Gatt server callback param of BK_GATTS_ADD_CHAR_EVT */

    // /**
    //  * @brief BK_GATTS_ADD_CHAR_DESCR_EVT
    //  */
    // struct gatts_add_char_descr_evt_param
    // {
    //     ql_gatt_status_t status;       /*!< Operation status */
    //     uint16_t attr_handle;           /*!< Descriptor attribute handle */
    //     uint16_t service_handle;        /*!< Service attribute handle */
    //     bk_bt_uuid_t descr_uuid;       /*!< Characteristic descriptor uuid */
    // } add_char_descr;                   /*!< Gatt server callback param of BK_GATTS_ADD_CHAR_DESCR_EVT */

    /**
     * @brief BK_GATTS_START_EVT
     */
    struct ql_gatts_start_evt_param
    {
        ql_gatt_status_t status;       /*!< Operation status */
        uint16_t service_handle;        /*!< Service attribute handle */
    } start;                            /*!< Gatt server callback param of BK_GATTS_START_EVT */

    /**
     * @brief BK_GATTS_STOP_EVT
     */
    struct ql_gatts_stop_evt_param {
        ql_gatt_status_t status;       /*!< Operation status */
        uint16_t service_handle;        /*!< Service attribute handle */
    } stop;                             /*!< Gatt server callback param of BK_GATTS_STOP_EVT */

    /**
     * @brief BK_GATTS_CONNECT_EVT
     */
    struct ql_gatts_connect_evt_param
    {
        uint16_t conn_id;               /*!< Connection id */
        uint8_t link_role;              /*!< Link role : master role = 0  ; slave role = 1*/
        ql_bd_addr_t remote_bda;       /*!< Remote bluetooth device address */
        ql_gatt_conn_params_t conn_params; /*!< current Connection parameters. Not used now */
    } connect;                          /*!< Gatt server callback param of BK_GATTS_CONNECT_EVT */

    /**
     * @brief BK_GATTS_DISCONNECT_EVT
     */
    struct ql_gatts_disconnect_evt_param
    {
        ql_gatt_conn_reason_t reason;  /*!< The reason of gatt connection close */
        uint16_t conn_id;               /*!< Connection id */
        ql_bd_addr_t remote_bda;       /*!< Remote bluetooth device address */
    } disconnect;                       /*!< Gatt server callback param of BK_GATTS_DISCONNECT_EVT */


    /**
     * @brief BK_GATTS_RESPONSE_EVT
     */
    struct ql_gatts_rsp_evt_param
    {
        ql_gatt_status_t status;       /*!< Operation status */
        uint16_t handle;                /*!< Attribute handle which send response */
    } rsp;                              /*!< Gatt server callback param of BK_GATTS_RESPONSE_EVT */

    /**
     * @brief BK_GATTS_CREAT_ATTR_TAB_EVT
     */
    struct ql_gatts_add_attr_tab_evt_param
    {
        ql_gatt_status_t status;       /*!< Operation status */
        ql_bt_uuid_t svc_uuid;         /*!< Service uuid type */
        uint16_t num_handle;            /*!< The number of the attribute handle to be added to the gatts database */
        uint16_t *handles;              /*!< The number to the handles */
    } add_attr_tab;                     /*!< Gatt server callback param of BK_GATTS_CREAT_ATTR_TAB_EVT */

    /**
     * @brief BK_GATTS_SET_ATTR_VAL_EVT
     */
     struct ql_gatts_set_attr_val_evt_param
     {
         uint16_t srvc_handle;           /*!< The service handle */
         uint16_t attr_handle;           /*!< The attribute  handle */
         ql_gatt_status_t status;       /*!< Operation status*/
     } set_attr_val;                     /*!< Gatt server callback param of BK_GATTS_SET_ATTR_VAL_EVT */

     /**
     * @brief BK_GATTS_SEND_SERVICE_CHANGE_EVT
     */
     struct ql_gatts_send_service_change_evt_param
     {
         ql_gatt_status_t status;       /*!< Operation status*/
         uint16_t conn_id;               /*!< Connection id */
         ql_bd_addr_t remote_bda;       /*!< Remote bluetooth device address */
     } service_change;                    /*!< Gatt server callback param of BK_GATTS_SEND_SERVICE_CHANGE_EVT */

} ql_ble_gatts_cb_param_t;


/**
  * @brief set the attribute value type
  */
typedef struct
{
    uint16_t attr_max_len;                                  /*!<  attribute max value length */
    uint16_t attr_len;                                      /*!<  attribute current value length */
    uint8_t  *attr_value;                                   /*!<  the pointer to attribute value */
} ql_attr_value_t;

/**
 * @brief Attribute description (used to create database)
 */
typedef struct
{
    ql_bt_uuid_t attr_type;                      /// attr type
    ql_bt_uuid_t attr_content;                   /// attr content if attr_type is service or char
    ql_attr_value_t value;                       /// Element value if attr_type is char or desc
    uint8_t prop;                    ///  char prop, only used if attr_type is char
    ql_gatt_perm_enum_t perm;                     /*!< Attribute permission*/
} ql_attr_desc_t;

typedef struct
{
#define QL_GATT_RSP_BY_APP             0
#define QL_GATT_AUTO_RSP               1
    /**
     * @brief if auto_rsp set to BK_GATT_RSP_BY_APP, means the response of Write/Read operation will by replied by application.
              if auto_rsp set to BK_GATT_AUTO_RSP, means the response of Write/Read operation will be replied by GATT stack automatically.
     */
    uint8_t auto_rsp;
}ql_attr_control_t;

/**
 * @brief attribute type added to the gatt server database
 */
typedef struct
{
    ql_attr_desc_t         att_desc;                       /*!< The attribute type */
    ql_attr_control_t      attr_control;                   /*!< The attribute control type, not used if attr type is service*/
} ql_gatts_attr_db_t;

typedef int32_t (* ql_gatts_cb_t)(ql_gatts_cb_event_t event, uint8_t gatts_if, ql_ble_gatts_cb_param_t *param);
#ifdef __cplusplus
} /*"C" */
#endif

#endif /* QL_BLE_DEF_H */
