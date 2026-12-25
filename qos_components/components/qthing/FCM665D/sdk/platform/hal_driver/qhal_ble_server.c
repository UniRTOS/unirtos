#include "qhal_ble_server.h"
#include "qhal_os_define.h"
#include "qhal_errorCode.h"
#include "ql_ble.h"
#include "qhal_log.h"
#include <stdlib.h>
#include <string.h>
#include "ql_ble.h"
#include "qhal_driver_define.h"
#include "qhal_system.h"


#ifdef CONFIG_PLATFORM_BRANCH_BK7258DM  /* 双模版本适配 */


extern oprt_ret qhal_ble_createDb(Qhal_ble_dbCfg_t *ble_db_cfg);
extern oprt_ret qhal_ble_gattsSendNtfValue(quint8_t conn_idx, quint32_t len, const quint8_t *buf, quint16_t att_idx);
extern oprt_ret qhal_ble_gattsSendIndValue(quint8_t conn_idx, quint32_t len, const quint8_t *buf, quint16_t att_idx);

oprt_ret Qhal_ble_createDb(Qhal_ble_dbCfg_t *ble_db_cfg)
{
    return qhal_ble_createDb(ble_db_cfg);
}

quint16_t Qhal_ble_setAccess(Qhal_ble_access_e access, qbool enable)
{
    quint16_t ret = 0;
    switch (access)
    {
         case QHAL_BLE_ACCESS_READ:
            ret = QL_GATT_CHAR_PROP_BIT_READ;
            break;
        case QHAL_BLE_ACCESS_WRITE_REQ:
            ret = QL_GATT_CHAR_PROP_BIT_WRITE;
            break;
        case QHAL_BLE_ACCESS_NTF:
            ret = QL_GATT_CHAR_PROP_BIT_NOTIFY;
            break;
        case QHAL_BLE_ACCESS_IND:
            ret = QL_GATT_CHAR_PROP_BIT_INDICATE;
            break;
        case QHAL_BLE_ACCESS_RI:
            ret = 0;
            break;
        case QHAL_BLE_ACCESS_CHAR_UUID_16:
            ret = 0;
            break;
        case QHAL_BLE_ACCESS_SVC_UUID_16:
            ret = 0;
            break;
        case QHAL_BLE_ACCESS_CHAR_UUID_128:
            ret = 0;
            break;
        case QHAL_BLE_ACCESS_SVC_UUID_128:
            ret = 0;
            break;
        default:
        break;
    }
    return ret;
}


oprt_ret Qhal_ble_advStart(quint8_t actv_idx, Qhal_ble_advParam_t *adv_param)
{
    ql_ble_gap_ext_adv_params_t ql_adv_param = {0};

    ql_adv_param.type = QL_BLE_GAP_SET_EXT_ADV_PROP_LEGACY_IND;
    ql_adv_param.interval_min = adv_param->interval_min;
    ql_adv_param.interval_max = adv_param->interval_max;
    ql_adv_param.channel_map = adv_param->channel_map;
    ql_adv_param.filter_policy = QL_BLE_ADV_ALLOW_SCAN_ANY_CON_ANY;
    ql_adv_param.primary_phy = QL_BLE_PHY_1MBPS;
    ql_adv_param.secondary_phy = QL_BLE_PHY_1MBPS;
    ql_adv_param.sid = 0;
    ql_adv_param.scan_req_notif = 0;
    ql_adv_param.own_addr_type = QL_BLE_ADDR_TYPE_PUBLIC;
    Qhal_system_sleepMs(100);

    ql_ble_errcode_t ret = ql_dm_ble_gap_set_adv_params(0,&ql_adv_param);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_set_adv_param fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    ret = ql_dm_ble_gap_set_adv_data(adv_param->advData, adv_param->advDataLen);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_set_adv_data fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    ret = ql_dm_ble_gap_set_scan_rsp_data(adv_param->respData, adv_param->respDataLen);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_set_scan_rsp_data fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    ret = ql_dm_ble_gap_start_advertising();
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_start_advertising fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}

oprt_ret Qhal_ble_advStop(quint8_t actv_idx)
{
    Qhal_system_sleepMs(100);
    ql_ble_errcode_t ret = ql_dm_ble_gap_stop_advertising();
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_dm_ble_gap_stop_advertising fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;

}

extern oprt_ret qhal_ble_get_peer_addr(quint8_t *mac);
oprt_ret Qhal_ble_updateParam(quint8_t conn_idx, quint16_t intv_min, quint16_t intv_max, quint16_t latency, quint16_t sup_to)
{
    UNUSED(conn_idx);
    ql_bd_addr_t connect_addr;
    qhal_ble_get_peer_addr(connect_addr);
    Qhal_log_output("ql_ble_update_param addr %02X:%02X:%02X:%02X:%02X:%02X\r\n", 
                    connect_addr[5],
                    connect_addr[4],
                    connect_addr[3],
                    connect_addr[2],
                    connect_addr[1],
                    connect_addr[0]);

    ql_ble_errcode_t ret = ql_dm_ble_update_conn_param(connect_addr, intv_min, intv_max, latency, sup_to);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_update_param fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    Qhal_log_output("ql_ble_update_param ret:%d\r\n", ret);
    return OPRT_OK;
}


oprt_ret Qhal_ble_gattsSendNtfValue(quint8_t conn_idx, quint32_t len, const quint8_t *buf, quint16_t att_idx)
{
    if(qhal_ble_gattsSendNtfValue(conn_idx,len,buf,att_idx) != OPRT_OK)
    {
        return OPRT_COM_ERROR;
    }
    return len;

}
oprt_ret Qhal_ble_gattsSendIndValue(quint8_t conn_idx, quint32_t len, const quint8_t *buf, quint16_t att_idx)
{
    if( qhal_ble_gattsSendIndValue(conn_idx,len,buf,att_idx) != OPRT_OK)
    {
        return OPRT_COM_ERROR;
    }
    return len;
}

oprt_ret Qhal_ble_gattsDisconnect(quint8_t conn_idx)
{
    ql_bd_addr_t connect_addr;
    qhal_ble_get_peer_addr(connect_addr);
    Qhal_log_output("%s\r\n",__func__);
    ql_ble_errcode_t ret = ql_dm_ble_disconnect(connect_addr);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("%s fail,ret:%d\r\n",__func__, ret);
        return OPRT_COM_ERROR;
    }
    Qhal_log_output("%s ret:%d\r\n",__func__, ret);
    return OPRT_OK;
}


#else

oprt_ret Qhal_ble_createDb(Qhal_ble_dbCfg_t *ble_db_cfg)
{
    uint8_t svc_id = 0;
    ql_ble_gatt_service_t service = {0};
    ql_ble_attm_desc_t *att_db = malloc(sizeof(ql_ble_attm_desc_t)*ble_db_cfg->att_db_nb);//注意free会有问题
    memset(att_db, 0, sizeof(ql_ble_attm_desc_t)*ble_db_cfg->att_db_nb);
    for(int i=0;i<ble_db_cfg->att_db_nb;i++)
    {
        memcpy(att_db[i].uuid, ble_db_cfg->att_db[i].uuid, 16);
        att_db[i].info = ble_db_cfg->att_db[i].perm;
        att_db[i].ext_info = ble_db_cfg->att_db[i].ext_perm;
        if(ble_db_cfg->att_db[i].max_size)
        {
            att_db[i].max_size = ble_db_cfg->att_db[i].max_size;
        }
    }

    service.prf_task_id = 0;
    memcpy((void *)&service.uuid, (const void *)ble_db_cfg->uuid, 16);
    //打印service.uuid
    // 打印 service.uuid
    Qhal_log_output("service.uuid: ");
    for (int i = 0; i < 16; i++) {
        Qhal_log_output("%02X ", service.uuid[i]);
    }
    Qhal_log_output("\r\n");
    service.att_db_nb = ble_db_cfg->att_db_nb;
    service.start_hdl = 0;
    service.att_db = att_db;
    service.svc_perm = QL_PERM_SET(SVC_UUID_LEN, UUID_16);

    ql_ble_errcode_t ret = ql_ble_create_db(&service, &svc_id);
    // ql_ble_set_max_mtu(512);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_create_db fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}

quint16_t Qhal_ble_setAccess(Qhal_ble_access_e access, qbool enable)
{
    quint16_t ret = 0;
    switch (access)
    {
         case QHAL_BLE_ACCESS_READ:
            ret = QL_PERM_SET(RD,ENABLE);
            break;
        case QHAL_BLE_ACCESS_WRITE_REQ:
            ret = QL_PERM_SET(WRITE_REQ,ENABLE);
            break;
        case QHAL_BLE_ACCESS_NTF:
            ret = QL_PERM_SET(NTF,ENABLE);
            break;
        case QHAL_BLE_ACCESS_IND:
            ret = QL_PERM_SET(IND,ENABLE);
            break;
        case QHAL_BLE_ACCESS_RI:
            ret = QL_PERM_SET(RI,ENABLE);
            break;
        case QHAL_BLE_ACCESS_CHAR_UUID_16:
            ret = QL_PERM_SET(UUID_LEN, UUID_16);
            break;
        case QHAL_BLE_ACCESS_SVC_UUID_16:
            ret = QL_PERM_SET(UUID_LEN, UUID_16);
            break;
        case QHAL_BLE_ACCESS_CHAR_UUID_128:
            ret = QL_PERM_SET(UUID_LEN, UUID_128);
            break;
        case QHAL_BLE_ACCESS_SVC_UUID_128:
            ret = QL_PERM_SET(SVC_UUID_LEN, UUID_128);
            break;
        default:
        break;
    }
    return ret;
}


oprt_ret Qhal_ble_advStart(quint8_t actv_idx, Qhal_ble_advParam_t *adv_param)
{
    ql_ble_adv_param_t ql_adv_param = {0};
    ql_adv_param.chnl_map = QL_BLE_ADV_CHAN_ALL;
    ql_adv_param.adv_intv_min = 160;
    ql_adv_param.adv_intv_max = 160;
    ql_adv_param.own_addr_type = QL_PUBLIC_ADDR;
    ql_adv_param.adv_type = QL_ADV_TYPE_LEGACY;
	ql_adv_param.adv_prop = QL_ADV_PROP_CONNECTABLE_BIT | QL_ADV_PROP_SCANNABLE_BIT; 
	ql_adv_param.prim_phy = QL_BLE_PHY_1MBPS;
	ql_adv_param.second_phy = QL_BLE_PHY_2MBPS;

    ql_ble_errcode_t ret = ql_ble_set_adv_param(ql_adv_param);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_set_adv_param fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    ret = ql_ble_set_adv_data(adv_param->advData, adv_param->advDataLen);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_set_adv_data fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    ret = ql_ble_set_scan_rsp_data(adv_param->respData, adv_param->respDataLen);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_set_scan_rsp_data fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    ret = ql_ble_start_advertising(0);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_start_advertising fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}

oprt_ret Qhal_ble_advStop(quint8_t actv_idx)
{
    ql_ble_errcode_t ret = ql_ble_stop_advertising();
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_stop_advertising fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}

oprt_ret Qhal_ble_updateParam(quint8_t conn_idx, quint16_t intv_min, quint16_t intv_max, quint16_t latency, quint16_t sup_to)
{
    ql_ble_errcode_t ret = ql_ble_update_param(conn_idx, intv_min, intv_max, latency, sup_to);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_update_param fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}

oprt_ret Qhal_ble_gattsSendNtfValue(quint8_t conn_idx, quint32_t len, const quint8_t *buf, quint16_t att_idx)
{
    ql_ble_errcode_t ret = ql_ble_gatts_send_ntf_value(conn_idx, 0, att_idx, (uint8_t *)buf, len);
    if(QL_BLE_SUCCESS != ret)
    {
          Qhal_log_output("%s fail,ret:%d\r\n",__func__, ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}

oprt_ret Qhal_ble_gattsSendIndValue(quint8_t conn_idx, quint32_t len, const quint8_t *buf, quint16_t att_idx)
{
    ql_ble_errcode_t ret = ql_ble_gatts_send_ind_value(conn_idx, 0, att_idx, (uint8_t *)buf, len);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("%s fail,ret:%d\r\n",__func__ ,ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}


oprt_ret Qhal_ble_gattsDisconnect(quint8_t conn_idx)
{
    ql_ble_errcode_t ret = ql_ble_disconnect(conn_idx);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("%s fail,ret:%d\r\n",__func__, ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}

#endif
