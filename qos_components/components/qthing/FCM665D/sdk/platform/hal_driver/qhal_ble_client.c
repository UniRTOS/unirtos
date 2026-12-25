#include "qhal_ble_client.h"
#include "qhal_errorCode.h"
#include "ql_ble.h"
#include <stdlib.h>
#include <string.h>
#include "qhal_log.h"


oprt_ret Qhal_ble_createConn(quint8_t actv_idx, quint16_t con_interval, quint16_t con_latency, quint16_t sup_to)
{
    UNUSED(actv_idx);
    UNUSED(con_interval);
    UNUSED(con_latency);
    UNUSED(sup_to);
    ql_ble_errcode_t ret = ql_ble_start_conn(con_interval, con_interval, con_latency, sup_to);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_start_conn fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}


oprt_ret Qhal_ble_stopConn(quint8_t actv_idx)
{
    ql_ble_errcode_t ret = ql_ble_disconnect(actv_idx);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_disconnect fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}

oprt_ret Qhal_ble_gattMtuSet(quint8_t conn_idx, quint16_t mtu_size)
{
    ql_ble_errcode_t ret = ql_ble_gatt_mtu_changes(conn_idx, mtu_size);
    if(QL_BLE_SUCCESS != ret)
    {
        Qhal_log_output("ql_ble_gatt_mtu_changes fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}




