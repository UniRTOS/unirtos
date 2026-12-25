#include "qhal_wifi_station.h"
#include "qhal_errorCode.h"
#include "qhal_types.h"
#include "qhal_log.h"
#include "ql_wlan.h"
#include "qhal_log.h"
#include "qhal_memory.h"
#include "qhal_semaphore.h"
#define SCAN_MAX_AP 64

static Qhal_sem_t Ql_wifiScanSem = NULL;
static int Qhal_wifi_scanAp_cb(void *arg, int event_module,int event_id, void *event_data)
{
    if(Ql_wifiScanSem)
    {
        Qhal_log_output("Qhal_wifi_scanAp cb\r\n");
        Qhal_semaphore_post(Ql_wifiScanSem);
    }
    return 0;
}

oprt_ret Qhal_wifi_scanAp(char *ssid, Qhal_wifi_apInfo_t **ap_ary, quint32_t *num)
{
    int ret = 0; 
    Qhal_wifi_apInfo_t *array = NULL;
    qint32_t i;
    qint32_t scan_cnt = 0;
    qint32_t ssid_len = 0;
    ql_scan_result_s apList = {0};

    Qhal_log_output("Qhal_wifi_scanAp Start\r\n");
    if (NULL == num)
    {
        return OPRT_INVALID_PARM;
    }

    ql_wlan_scan_ap_reg_cb(Qhal_wifi_scanAp_cb);

    if(NULL != ssid)
    {
        //扫描指定的网络
        ret = ql_wlan_start_assign_scan((uint8_t **)&ssid,1);
    }
    else
    {
        Qhal_log_output("ql_wlan_start_scan\r\n");
        //启动网络扫描
        ret = ql_wlan_start_scan();
    }

    if(ret < 0)
    {
        Qhal_log_output("start scan err\r\n");
        return OPRT_COM_ERROR;
    }

    Qhal_semaphore_init(&Ql_wifiScanSem, 0, 1);
    if(OPRT_OK != Qhal_semaphore_wait(Ql_wifiScanSem, 3000))
    {
        Qhal_log_output("wait scan cb timeout\r\n");
        return OPRT_COM_ERROR;
    }
    Qhal_semaphore_release(Ql_wifiScanSem);
    Ql_wifiScanSem = NULL;
    
     Qhal_log_output("get result\r\n");
    if ((ql_wlan_sta_scan_result(&apList) != 0) || (0 == apList.apnum))
    {
        return OPRT_COM_ERROR;
    }
    Qhal_log_output("get result end\r\n");
    scan_cnt = apList.apnum;
    if (scan_cnt > SCAN_MAX_AP)
    {
        scan_cnt = SCAN_MAX_AP;
    }
    for(uint8_t i = 0; i < scan_cnt; i++)
    {
        Qhal_log_output("scan ap result :%s, %d, %02x:%02x:%02x:%02x:%02x:%02x, %d, %d\r\n",
            (char *)apList.ql_aplist_s[i].ssid, apList.ql_aplist_s[i].security, apList.ql_aplist_s[i].bssid[0],
            apList.ql_aplist_s[i].bssid[1], apList.ql_aplist_s[i].bssid[2],apList.ql_aplist_s[i].bssid[3], 
            apList.ql_aplist_s[i].bssid[4], apList.ql_aplist_s[i].bssid[5], apList.ql_aplist_s[i].channel, apList.ql_aplist_s[i].appower);
    }
    if (0 == scan_cnt)
    {
        Qhal_mem_free(apList.ql_aplist_s);
        return OPRT_COM_ERROR;
    }

    array = (Qhal_wifi_apInfo_t *)Qhal_mem_malloc(sizeof(Qhal_wifi_apInfo_t) * scan_cnt);
    if (NULL == array)
    {
        Qhal_mem_free(apList.ql_aplist_s);
        return OPRT_MALLOC_FAILED;
    }
    memset(array, 0, (sizeof(Qhal_wifi_apInfo_t) * scan_cnt));
    for (i = 0; i < scan_cnt; i++)
    {
        array[i].channel = apList.ql_aplist_s[i].channel;
        array[i].rssi = apList.ql_aplist_s[i].appower;
        memmove(array[i].bssid,apList.ql_aplist_s[i].bssid,6);

        ssid_len = strlen(apList.ql_aplist_s[i].ssid);
        if (ssid_len > QHAL_WIFI_SSID_LEN)
        {
            ssid_len = QHAL_WIFI_SSID_LEN;
        }
        memmove(array[i].ssid,apList.ql_aplist_s[i].ssid,ssid_len);
        array[i].s_len = ssid_len;
        array[i].security = apList.ql_aplist_s[i].security;

    }
    *ap_ary = array;
    *num = scan_cnt & 0xff;
    Qhal_mem_free(apList.ql_aplist_s);
    return OPRT_OK;
}




oprt_ret Qhal_wifi_stationGetBssid(quint8_t *mac)
{
    ql_link_status_s sta = {0};
    if (NULL == mac)
    {
        return OPRT_INVALID_PARM;
    }
    int ret = ql_wlan_get_link_status(&sta);
    if (0 != ret)
    {
        Qhal_log_output("ql_wlan_get_link_status fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    memcpy(mac, sta.bssid, 6);
    return OPRT_OK;
}

oprt_ret Qhal_wifi_setCountryCode(Qhal_wifi_countryCode_e code)
{
    ql_wifi_country_e conf;
    if(code == QHAL_WIFI_COUNTRY_CODE_CN)
    {
        conf = CN;
    }
    else if(code == QHAL_WIFI_COUNTRY_CODE_US)
    {
        conf = USA;
    }
    else if(code == QHAL_WIFI_COUNTRY_CODE_JP)
    {
        conf = JP;
    }
    else
    {
        return OPRT_NOT_SUPPORTED;
    }
    return (0 == ql_wlan_set_country(conf) ? OPRT_OK : OPRT_COM_ERROR);
}




oprt_ret Qhal_wifi_stationConnect(char *ssid, char *passwd, char *bssid, quint8_t pdpcid)
{
    ql_network_init_s wNetConfig = {0};
    if (NULL == passwd)
    {
        passwd = "";
    }
    if (NULL == ssid || strlen(ssid) > sizeof(wNetConfig.wifi_ssid) - 1 || strlen(passwd) > sizeof(wNetConfig.wifi_key) - 1)
    {
        return OPRT_INVALID_PARM;
    }
    strcpy((char *)wNetConfig.wifi_ssid, (const char *)ssid);
    strcpy((char *)wNetConfig.wifi_key, (const char *)passwd);
    wNetConfig.wifi_mode = QL_STATION;
    wNetConfig.dhcp_mode = 1;
    return (0 == ql_wlan_start(&wNetConfig) ? OPRT_OK : OPRT_COM_ERROR);
}

oprt_ret Qhal_wifi_stationDisconnect()
{
    ql_wlan_stop(QL_STATION);
    return OPRT_OK;
}

oprt_ret Qhal_wifi_stationGetRssi(qint8_t *rssi)
{
    ql_link_status_s sta;

    if (NULL == rssi)
    {
        return OPRT_INVALID_PARM;
    }
    int ret = ql_wlan_get_link_status(&sta);
    if (0 != ret)
    {
        Qhal_log_output("ql_wlan_get_link_status fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    *rssi = sta.wifi_strength;
    return OPRT_OK;
}

oprt_ret Qhal_wifi_stationGetStatus(Qhal_wifi_stationStat_e *stat)
{
    ql_link_status_s link_status = {0};
    if (NULL == stat)
    {
        return OPRT_INVALID_PARM;
    }
    int ret = ql_wlan_get_link_status(&link_status);
    Qhal_log_output("ql_wlan_get_link_status conn_state:%d,ret:%d\r\n", link_status.conn_state, ret);
    if(0 != ret)
    {
        *stat = QHAL_WIFI_STATION_STAT_IDLE;
    }
    else if((0 == link_status.conn_state)||(0 > link_status.conn_state))//此接口描述不清晰，0为断连，>0为连接成功
    {
        *stat = QHAL_WIFI_STATION_STAT_CONN_FAIL;
    }
    else 
    {
        *stat = QHAL_WIFI_STATION_STAT_CONN_SUCCESS;
    }
    return OPRT_OK;
}