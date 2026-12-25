#include "qhal_ble_base.h"
#include "qhal_ble_client.h"
#include "qhal_ble_server.h"
#include "qhal_errorCode.h"
#include "ql_ble.h"
#include <stdlib.h>
#include <string.h>
#include "ql_ble.h"
#include "qhal_log.h"
#include "qhal_driver_define.h"
#include "qhal_system.h"

static quint16_t g_bleMtu = 0;
static Qhal_ble_noticeCb_f g_noticeFunc = NULL;

#ifdef CONFIG_PLATFORM_BRANCH_BK7258DM  /* 双模版本适配 */
#define QL_GATT_AUTO_RSP   1
#define QL_GATT_UUID_PRI_SERVICE            0x2800
#define QL_GATT_UUID_CHAR_DECLARE           0x2803
#define QL_GATT_UUID_CHAR_CLIENT_CONFIG     0x2902
#define QL_GATT_UUID_CHAR_USER_DESCRIPTION  0x2901

#define QL_GATT_ATTR_TYPE(iuuid) {.len = QL_UUID_LEN_16, .uuid = {.uuid16 = iuuid}}
#define QL_GATT_ATTR_CONTENT(iuuid) {.len = QL_UUID_LEN_16, .uuid = {.uuid16 = iuuid}}
#define QL_GATT_ATTR_VALUE(ilen, ivalue) {.attr_max_len = ilen, .attr_len = ilen, .attr_value = ivalue}
typedef struct
{
    uint8_t gatts_if;
    uint16_t gatts_conn_handle;
    ql_bd_addr_t gatts_peer_addr;
} ble_at_gatt_ctx_handle_t;

#define INVALID_ATTR_HANDLE 0
static uint8_t qth_char_buff[512] = {0};
static uint16_t s_service_attr_handle = INVALID_ATTR_HANDLE;
static uint16_t s_char_attr_handle = INVALID_ATTR_HANDLE;

static uint16_t s_char_desc_attr_handle = INVALID_ATTR_HANDLE;
static uint16_t qth_char_desc_buff = 0;
static ble_at_gatt_ctx_handle_t qth_dm_gatt_api;
ql_gatts_attr_db_t qth_gatts_attr_db_service[3] = {0};

static quint16_t ble_connidx;

oprt_ret qhal_ble_get_peer_addr(quint8_t *mac)
{
   memcpy(mac, qth_dm_gatt_api.gatts_peer_addr, 6);
   return OPRT_OK;
}
oprt_ret qhal_ble_gattsSendNtfValue(quint8_t conn_idx, quint32_t len, const quint8_t *buf, quint16_t att_idx)
{
    Qhal_log_output("<<<<<<<<<<<<<<<<<<<<ql_dm_ble_gatts_send_ntf_value >>>>>>>>>>>>>>>>\r\n");
    ql_ble_errcode_t ret = ql_dm_ble_gatts_send_ntf_value(qth_dm_gatt_api.gatts_if,qth_dm_gatt_api.gatts_conn_handle, s_char_attr_handle, (uint8_t *)buf, len);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("<<<<<<<<<<<<<<<<<<<<ql_dm_ble_gatts_send_ntf_value fail>>>>>>>>>>>>>>>>,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
   // g_noticeFunc(QHAL_BLE_5_TX_DONE,NULL);
    return OPRT_OK;
}

oprt_ret qhal_ble_gattsSendIndValue(quint8_t conn_idx, quint32_t len, const quint8_t *buf, quint16_t att_idx)
{
    Qhal_log_output("<<<<<<<<<<<<<<<<<<<<ql_ble_gatts_send_ind_value >>>>>>>>>>>>>>>>\r\n");
    ql_ble_errcode_t ret = ql_dm_ble_gatts_send_ind_value(qth_dm_gatt_api.gatts_if,qth_dm_gatt_api.gatts_conn_handle, s_char_attr_handle, (uint8_t *)buf, len);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("<<<<<<<<<<<<<<<<<<<<<<ql_ble_gatts_send_ind_value fail>>>>>>>>>>>>>>>>>>>>,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}

oprt_ret qhal_ble_createDb(Qhal_ble_dbCfg_t *ble_db_cfg)
{
    qint16_t service_uuid = (ble_db_cfg->uuid[1] << 8) | ble_db_cfg->uuid[0];
    quint16_t char_uuid = (ble_db_cfg->att_db[2].uuid[1] << 8 ) |ble_db_cfg->att_db[2].uuid[0];
    quint16_t desc_uuid = (ble_db_cfg->att_db[3].uuid[1] << 8 ) |ble_db_cfg->att_db[3].uuid[0];
    // 主服务声明
    qth_gatts_attr_db_service[0] = (ql_gatts_attr_db_t) {
        .att_desc = {
            .attr_type =  QL_GATT_ATTR_TYPE(QL_GATT_UUID_PRI_SERVICE),
            .attr_content = QL_GATT_ATTR_CONTENT(service_uuid),
        }
    };
    // 特征1声明
    qth_gatts_attr_db_service[1] = (ql_gatts_attr_db_t) {
        .att_desc = {
            .attr_type = QL_GATT_ATTR_TYPE(QL_GATT_UUID_CHAR_DECLARE),
            .attr_content =  QL_GATT_ATTR_CONTENT(char_uuid),
            .value = QL_GATT_ATTR_VALUE(sizeof(qth_char_buff), qth_char_buff),
            .prop = ble_db_cfg->att_db[2].perm,
            .perm = ble_db_cfg->att_db[3].perm,
        },
        .attr_control = {.auto_rsp = QL_GATT_AUTO_RSP}
    };
     // 特征1的客户端配置描述符
    qth_gatts_attr_db_service[2] = (ql_gatts_attr_db_t) {
        .att_desc = {
            .attr_type = QL_GATT_ATTR_TYPE(desc_uuid),
            .value = QL_GATT_ATTR_VALUE(sizeof(qth_char_desc_buff), (uint8_t *)&qth_char_desc_buff),
            .perm = ble_db_cfg->att_db[3].perm,
        },
        .attr_control = {.auto_rsp = QL_GATT_AUTO_RSP}
    };
    ql_ble_errcode_t ret  = ql_dm_ble_gatts_create_attr_tab(qth_gatts_attr_db_service,qth_dm_gatt_api.gatts_if,
    sizeof(qth_gatts_attr_db_service) / sizeof(qth_gatts_attr_db_service[0]),30);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_create_db fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    ret = ql_dm_ble_gatts_start_service(s_service_attr_handle);
     if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_create_db fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}


static void qhal_ble_gap_event_cb(ql_ble_gap_cb_event_t event, ql_ble_gap_cb_param_t *param)
{
    if(!g_noticeFunc)
    {
        return;
    }
    Qhal_log_output("%s gap event:%d \r\n",__func__,event);
    switch (event)
    {
        case QL_BLE_GAP_CONNECT_COMPLETE_EVT:
        {
            Qhal_ble_connInd_t qhal_param;
            struct ql_ble_connect_complete_param *conn_ind = (struct ql_ble_connect_complete_param *)param;
            qhal_param.conn_idx = conn_ind->conn_intv;
            ble_connidx = conn_ind->conn_intv;
            memcpy(qhal_param.peer_addr,conn_ind->remote_bda,6);
            memcpy(qth_dm_gatt_api.gatts_peer_addr, conn_ind->remote_bda, 6);
            qhal_param.peer_addr_type = conn_ind->remote_bda_type;
            g_bleMtu = 23; /* 默认值23 */
            g_noticeFunc(QHAL_BLE_5_CONNECT_EVENT,&qhal_param);
            break;
        }
     
        case QL_BLE_GAP_DISCONNECT_COMPLETE_EVT:
        {
            Qhal_ble_disconInd_t qhal_param;
            struct ql_ble_disconnect_complete_param *discon_ind = (typeof(discon_ind))param;
            qhal_param.conn_idx = ble_connidx;
            qhal_param.reason = discon_ind->reason;
            switch (discon_ind->reason)
            {
                case 0x13:
                case 0x14:
                case 0x15:
                    g_noticeFunc(QHAL_BLE_DISCONNECTED_BY_PEER,&qhal_param);
                break;
                case 0x16:
                    g_noticeFunc(QHAL_BLE_DISCONNECTED_BY_SELF,&qhal_param);
                break;
                case 0x08:
                case 0x28:
                    g_noticeFunc(QHAL_BLE_DISCONNECTED_BY_CON_TIMEOUT,&qhal_param);
                break;

                default:
                    if(discon_ind->reason !=0)
                    {
                        g_noticeFunc(QHAL_BLE_DISCONNECTED_BY_OTHER_REASON,&qhal_param);  
                    }
                    break;  
            }
            break;
        }
        case QL_BLE_ADV_STOP_EVENT: /* 广播停止事件 */
            break;
        case QL_BLE_GAP_UPDATE_CONN_PARAMS_EVT:/* 连接参数更新事件 */
            Qhal_log_output("QL_BLE_CONN_PARAM_UPDATE_EVENT gap event: %d \r\n",event);
            Qhal_ble_conParam_t qhal_conn_param;
           // ql_ble_conn_update_params_t *conn_param = &param->update_conn_param_req.param;

            struct ql_ble_update_conn_params_evt_param *conn_param = (typeof(conn_param))param;
            if (conn_param->status)
            {
                Qhal_log_output("update conn param err 0x%x", conn_param->status);
            }
            else
            {
                Qhal_log_output("QL_BLE_CONN_PARAM_UPDATE_EVENT\r\n");
                Qhal_log_output(" min_int:%d, max_int:%d,latency:%d  sup_to:%d \r\n",conn_param->min_int, conn_param->max_int,conn_param->latency, conn_param->timeout);
                Qhal_log_output("cur conn_int:%d \r\n",conn_param->conn_int);
                //qhal_conn_param.conn_idx = conn_param->conn_idx;
                qhal_conn_param.interval_min = conn_param->min_int;
                qhal_conn_param.interval_max = conn_param->max_int;
                qhal_conn_param.latency = conn_param->latency;
                qhal_conn_param.sup_to = conn_param->timeout;

                g_noticeFunc(QHAL_BLE_CONN_PARAM_UPDATE_EVENT,&qhal_conn_param); 
            }
            break;
        case QL_BLE_BOND_START_EVENT:
            break;
        case QL_BLE_BOND_FAIL_EVENT:
            
            break;
        default:
            break;
    }
}

static uint16_t *const qhal_attr_handle_list[sizeof(qth_gatts_attr_db_service) / sizeof(qth_gatts_attr_db_service[0])] =
{
    &s_service_attr_handle,
    &s_char_attr_handle,
    &s_char_desc_attr_handle,
};
static int32_t qhal_ble_gatt_event_cb(ql_gatts_cb_event_t event, uint8_t gatts_if, ql_ble_gatts_cb_param_t *comm_param)
{
    Qhal_log_output("gatt event:%d\r\n", event);
    switch (event)
    {
    case QL_GATTS_WRITE_EVT:
    {
        Qhal_log_output("QL_GATTS_WRITE_EVT\r\n");
        Qhal_ble_writeReq_t parm;
        struct ql_gatts_write_evt_param *param = (typeof(param))comm_param;
        parm.conn_idx = ble_connidx;
        parm.len = param->len;
        parm.value = param->value;
        parm.att_idx = 2;
        g_noticeFunc(QHAL_BLE_5_WRITE_EVENT,&parm);
        break;
    }
    case QL_GATTS_READ_EVT:
    {
         Qhal_log_output("QL_GATTS_READ_EVT\r\n");
        g_noticeFunc(QHAL_BLE_5_READ_EVENT,NULL);
        break;
    }  
    case QL_GATTS_MTU_EVT:
    {
        Qhal_log_output("QL_GATTS_MTU_EVT\r\n");
        Qhal_ble_mtuChange_t qhal_param;
        struct ql_gatts_mtu_evt_param *mtu_change = (typeof(mtu_change))comm_param;
        qhal_param.conn_idx = mtu_change->conn_id;
        qhal_param.mtu_size = mtu_change->mtu;
        g_bleMtu = mtu_change->mtu;
        g_noticeFunc(QHAL_BLE_5_MTU_CHANGE,&qhal_param);
        break;
    }
    case QL_GATTS_CREAT_ATTR_TAB_EVT:
    {
        struct ql_gatts_add_attr_tab_evt_param *param = (typeof(param))comm_param;

        Qhal_log_output("GATTS_CREAT_ATTR_TAB_EVT status:%d num_handle:%d\r\n", param->status, param->num_handle);
         for (int i = 0; i < param->num_handle; ++i)
            {
                *qhal_attr_handle_list[i] = param->handles[i];
            }
            ql_dm_ble_gatts_start_service(s_service_attr_handle);
        break;
    }
    case QL_GATTS_CONNECT_EVT:
    {
        struct ql_gatts_connect_evt_param *param = (typeof(param))comm_param;

        Qhal_log_output("GATTS_CONNECT_EVT link_role %d,addr %02X:%02X:%02X:%02X:%02X:%02X\r\n", param->link_role,
                    param->remote_bda[5],
                    param->remote_bda[4],
                    param->remote_bda[3],
                    param->remote_bda[2],
                    param->remote_bda[1],
                    param->remote_bda[0]);

        qth_dm_gatt_api.gatts_conn_handle = param->conn_id;
    }
    break;
    case QL_BLE_GATT_MSG_NTF_REQ:
        break;
    case QL_BLE_GATT_MSG_DISC_SVC:
        break; 
        //TODO
    // case QL_BLE_GATT_MSG_CMP_EVT:
    //     {
    //         Qhal_ble_txdone_t parm;
    //         parm.conn_idx = param->conn_id;
    //         parm.status = param->param.cmp.status;
    //         if(QL_BLE_GATT_OP_NOTIFY == param.param.op.operation)
    //         {
    //             parm.operation = 1;
    //         }
    //         else if(QL_BLE_GATT_OP_INDICATION == param.param.op.operation)
    //         {
    //             parm.operation = 0;
    //         }
    //         g_noticeFunc(QHAL_BLE_5_TX_DONE,&parm);
    //     }
    //     break;

    default:
        break;
    }
    return 0;
}


oprt_ret Qhal_ble_setNoticeCb(Qhal_ble_noticeCb_f func)
{
    uint8_t periphera_demo_name[] = "FCM665D";

    ql_dm_ble_set_dev_name((uint8_t *) periphera_demo_name , strlen((char *)periphera_demo_name));

    ql_dm_ble_gap_register_callback(qhal_ble_gap_event_cb);
    ql_dm_ble_gatts_register_callback(qhal_ble_gatt_event_cb);
    ql_dm_ble_gatts_app_register(0);
    g_noticeFunc = func;
    return OPRT_OK;
}



#else


static quint16_t qhal_ble_gatt_event_cb(ql_ble_gatt_msg_t *p_msg)
{
    Qhal_log_output("%s, msg_evt: [%d], conn_idx: [%d] \r\n", __func__, p_msg->msg_evt, p_msg->conn_idx);
    switch (p_msg->msg_evt)
    {
    case QL_BLE_GATT_MSG_WRITE_REQ:
    {
        Qhal_ble_writeReq_t parm;
        parm.conn_idx = p_msg->conn_idx;
        parm.len = p_msg->param.report.data.len;
        parm.prf_id = p_msg->param.report.svc_id;
        parm.value = p_msg->param.report.data.data;
        parm.att_idx = p_msg->param.report.att_idx;
        g_noticeFunc(QHAL_BLE_5_WRITE_EVENT,&parm);
        break;
    }
    case QL_BLE_GATT_MSG_READ_REQ:
    {
        g_noticeFunc(QHAL_BLE_5_READ_EVENT,NULL);
        break;
    }  
    case QL_BLE_GATT_MSG_NTF_REQ:

        break;
    case QL_BLE_GATT_MSG_DISC_SVC:
        break; 
    case QL_BLE_GATT_MSG_CMP_EVT:
    {
        Qhal_ble_txdone_t parm;
        parm.conn_idx = p_msg->conn_idx;
        parm.status = p_msg->param.op.status;
        if(QL_BLE_GATT_OP_NOTIFY == p_msg->param.op.operation)
        {
            parm.operation = 1;
        }
        else if(QL_BLE_GATT_OP_INDICATION == p_msg->param.op.operation)
        {
            parm.operation = 0;
        }
        g_noticeFunc(QHAL_BLE_5_TX_DONE,&parm);
        break;
    }
    default:
        break;
    }
    return 0;
}

static void qhal_ble_gap_event_cb(ql_ble_notify_t notice, void *param)
{
    if(!g_noticeFunc)
    {
        return;
    }
    Qhal_log_output("%s, notice: [%d] \r\n", __func__, notice);
    switch (notice)
    {
        case QL_BLE_STACK_OK:
            g_noticeFunc(QHAL_BLE_5_STACK_OK,NULL);
            break;
        case QL_BLE_REPORT_ADV_EVENT:
        {
            Qhal_ble_recvAdv_t qhal_param;
            ql_ble_recv_adv_t *recv_adv = (ql_ble_recv_adv_t *)param;
            qhal_param.actv_idx = 0;
            qhal_param.evt_type = recv_adv->adv_type;
            qhal_param.adv_addr_type = recv_adv->adv_addr_type;
            memcpy(qhal_param.adv_addr, recv_adv->adv_addr, 6);
            qhal_param.data_len = recv_adv->data_len;
            qhal_param.data = recv_adv->data;
            qhal_param.rssi = recv_adv->rssi;
            g_noticeFunc(QHAL_BLE_5_REPORT_ADV,&qhal_param);
            break;
        }
        case QL_BLE_CONNECT_EVENT:
        {
            Qhal_ble_connInd_t qhal_param;
            ql_ble_conn_ind_t *conn_ind = (ql_ble_conn_ind_t *)param;
            qhal_param.conn_idx = conn_ind->conn_idx;
            memcpy(qhal_param.peer_addr,conn_ind->peer_addr,6);
            qhal_param.peer_addr_type = conn_ind->peer_addr_type;
            g_bleMtu = 23; /* 默认值23 */
            g_noticeFunc(QHAL_BLE_5_CONNECT_EVENT,&qhal_param);
            break;
        }
        case QL_BLE_MTU_CHANGE_EVENT:
        {
            Qhal_ble_mtuChange_t qhal_param;
            ql_ble_mtu_change_t *mtu_change = (ql_ble_mtu_change_t *)param;
            qhal_param.conn_idx = mtu_change->conn_idx;
            qhal_param.mtu_size = mtu_change->mtu;
            g_bleMtu = mtu_change->mtu;
            g_noticeFunc(QHAL_BLE_5_MTU_CHANGE,&qhal_param);
            break;
        }
        case QL_BLE_DISCONNECT_EVENT:
        {
            Qhal_ble_disconInd_t qhal_param;
            ql_ble_discon_ind_t *discon_ind = (ql_ble_discon_ind_t *)param;
            qhal_param.conn_idx = discon_ind->conn_idx;
            qhal_param.reason = discon_ind->reason;
            switch (discon_ind->reason)
            {
                case 0x13:
                case 0x14:
                case 0x15:
                    g_noticeFunc(QHAL_BLE_DISCONNECTED_BY_PEER,&qhal_param);
                break;
                case 0x16:
                    g_noticeFunc(QHAL_BLE_DISCONNECTED_BY_SELF,&qhal_param);
                break;
                case 0x08:
                case 0x28:
                    g_noticeFunc(QHAL_BLE_DISCONNECTED_BY_CON_TIMEOUT,&qhal_param);
                break;

                default:
                    g_noticeFunc(QHAL_BLE_DISCONNECTED_BY_OTHER_REASON,&qhal_param);  
                    break;  
            }
            break;
        }
        case QL_BLE_ADV_STOP_EVENT: /* 广播停止事件 */
            break;
        case QL_BLE_CONN_PARAM_UPDATE_EVENT:/* 连接参数更新事件 *///todo这里如何拒绝？
            break;
        case QL_BLE_BOND_START_EVENT:
            break;
        case QL_BLE_BOND_FAIL_EVENT:
            
            break;
        default:
            break;
    }
}


oprt_ret Qhal_ble_setNoticeCb(Qhal_ble_noticeCb_f func)
{
    uint8_t periphera_demo_name[] = "FCM665D";

    ql_ble_set_dev_name((uint8_t *) periphera_demo_name , strlen((char *)periphera_demo_name));

    ql_ble_set_notice_cb(qhal_ble_gap_event_cb);
    ql_ble_gatt_init(qhal_ble_gatt_event_cb);
    g_noticeFunc = func;
    return OPRT_OK;
}

#endif

oprt_ret Qhal_ble_init(void)
{
    return OPRT_OK;
}

oprt_ret Qhal_ble_deinit(void)
{
    return OPRT_COM_ERROR;//没有此接口时，直接返回错误，避免返回成功，后面重复init,重复设置Qhal_ble_createDb及回调函数
}


uint8_t Qhal_ble_getIdleActvIdxHandle()
{
    return 0;
}

quint16_t Qhal_ble_gattMtuGet(quint8_t conn_idx)
{
    UNUSED(conn_idx);
    return g_bleMtu;
}

oprt_ret Qhal_ble_getMac(quint8_t *mac)
{
    quint8_t ble_mac[6] = {0};
    ql_ble_errcode_t ret = ql_ble_address_get(ble_mac);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_address_get fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    memmove(mac, ble_mac, 6);
    return OPRT_OK;
}