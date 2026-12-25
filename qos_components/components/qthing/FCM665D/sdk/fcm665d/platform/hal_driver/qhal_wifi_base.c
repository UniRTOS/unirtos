#include "qhal_wifi_base.h"
#include "qhal_errorCode.h"
#include "qhal_types.h"
#include "qhal_log.h"
#include "ql_wlan.h"
#include "qhal_log.h"
#include "ql_wlan_def.h"
#include "qhal_memory.h"
#include "qhal_semaphore.h"
#include <components/system.h>


#define MAC_LENGTH 6

typedef enum {
	WIFI_REASON_RESERVED = 0,
	WIFI_REASON_UNSPECIFIED = 1,
	WIFI_REASON_PREV_AUTH_NOT_VALID = 2,
	WIFI_REASON_DEAUTH_LEAVING = 3,
	WIFI_REASON_DISASSOC_DUE_TO_INACTIVITY = 4,
	WIFI_REASON_DISASSOC_AP_BUSY = 5,
	WIFI_REASON_CLASS2_FRAME_FROM_NONAUTH_STA = 6,
	WIFI_REASON_CLASS3_FRAME_FROM_NONASSOC_STA = 7,
	WIFI_REASON_DISASSOC_STA_HAS_LEFT = 8,
	WIFI_REASON_STA_REQ_ASSOC_WITHOUT_AUTH = 9,
	WIFI_REASON_PWR_CAPABILITY_NOT_VALID = 10,
	WIFI_REASON_SUPPORTED_CHANNEL_NOT_VALID = 11,
	WIFI_REASON_BSS_TRANSITION_DISASSOC = 12,
	WIFI_REASON_INVALID_IE = 13,
	WIFI_REASON_MICHAEL_MIC_FAILURE = 14,
	WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT = 15,
	WIFI_REASON_GROUP_KEY_UPDATE_TIMEOUT = 16,
	WIFI_REASON_IE_IN_4WAY_DIFFERS = 17,
	WIFI_REASON_GROUP_CIPHER_NOT_VALID = 18,
	WIFI_REASON_PAIRWISE_CIPHER_NOT_VALID = 19,
	WIFI_REASON_AKMP_NOT_VALID = 20,
	WIFI_REASON_UNSUPPORTED_RSN_IE_VERSION = 21,
	WIFI_REASON_INVALID_RSN_IE_CAPAB = 22,
	WIFI_REASON_IEEE_802_1X_AUTH_FAILED = 23,
	WIFI_REASON_CIPHER_SUITE_REJECTED = 24,
	WIFI_REASON_TDLS_TEARDOWN_UNREACHABLE = 25,
	WIFI_REASON_TDLS_TEARDOWN_UNSPECIFIED = 26,
	WIFI_REASON_SSP_REQUESTED_DISASSOC = 27,
	WIFI_REASON_NO_SSP_ROAMING_AGREEMENT = 28,
	WIFI_REASON_BAD_CIPHER_OR_AKM = 29,
	WIFI_REASON_NOT_AUTHORIZED_THIS_LOCATION = 30,
	WIFI_REASON_SERVICE_CHANGE_PRECLUDES_TS = 31,
	WIFI_REASON_UNSPECIFIED_QOS_REASON = 32,
	WIFI_REASON_NOT_ENOUGH_BANDWIDTH = 33,
	WIFI_REASON_DISASSOC_LOW_ACK = 34,
	WIFI_REASON_EXCEEDED_TXOP = 35,
	WIFI_REASON_STA_LEAVING = 36,
	WIFI_REASON_END_TS_BA_DLS = 37,
	WIFI_REASON_UNKNOWN_TS_BA = 38,
	WIFI_REASON_TIMEOUT = 39,
	WIFI_REASON_PEERKEY_MISMATCH = 45,
	WIFI_REASON_AUTHORIZED_ACCESS_LIMIT_REACHED = 46,
	WIFI_REASON_EXTERNAL_SERVICE_REQUIREMENTS = 47,
	WIFI_REASON_INVALID_FT_ACTION_FRAME_COUNT = 48,
	WIFI_REASON_INVALID_PMKID = 49,
	WIFI_REASON_INVALID_MDE = 50,
	WIFI_REASON_INVALID_FTE = 51,
	WIFI_REASON_MESH_PEERING_CANCELLED = 52,
	WIFI_REASON_MESH_MAX_PEERS = 53,
	WIFI_REASON_MESH_CONFIG_POLICY_VIOLATION = 54,
	WIFI_REASON_MESH_CLOSE_RCVD = 55,
	WIFI_REASON_MESH_MAX_RETRIES = 56,
	WIFI_REASON_MESH_CONFIRM_TIMEOUT = 57,
	WIFI_REASON_MESH_INVALID_GTK = 58,
	WIFI_REASON_MESH_INCONSISTENT_PARAMS = 59,
	WIFI_REASON_MESH_INVALID_SECURITY_CAP = 60,
	WIFI_REASON_MESH_PATH_ERROR_NO_PROXY_INFO = 61,
	WIFI_REASON_MESH_PATH_ERROR_NO_FORWARDING_INFO = 62,
	WIFI_REASON_MESH_PATH_ERROR_DEST_UNREACHABLE = 63,
	WIFI_REASON_MAC_ADDRESS_ALREADY_EXISTS_IN_MBSS = 64,
	WIFI_REASON_MESH_CHANNEL_SWITCH_REGULATORY_REQ = 65,
	WIFI_REASON_MESH_CHANNEL_SWITCH_UNSPECIFIED = 66,

	WIFI_REASON_BEACON_LOST = 256,       /**< The BK STA can't detect the beacon of the connected AP */
	WIFI_REASON_NO_AP_FOUND = 257,       /**< Can't find the target AP */
	WIFI_REASON_WRONG_PASSWORD = 258,    /**< The password is wrong */
	WIFI_REASON_DISCONNECT_BY_APP = 259, /**< The BK STA disconnected by application */
	WIFI_REASON_DHCP_TIMEOUT = 260,      /**<The BK STA dhcp timeout, 20s**/
	WIFI_REASON_MAX,                     /**<The BK STA connect success*/
} wifi_err_reason_t;

static Qhal_wifi_eventCb_f wifi_event_cb = NULL;
typedef struct
{
    ql_system_event_id_e ql_event;
    Qhal_wifi_event_e qhal_event;
} qhal_wifi_event_map_s;
qhal_wifi_event_map_s wifi_event_map[]={
    {QL_SYSTEM_EVENT_WIFI_READY,          QHAL_WIFI_EVENT_READY},
    {QL_SYSTEM_EVENT_STA_CONNECTED,       QHAL_WIFI_EVENT_STA_CONNECTED},
    {QL_SYSTEM_EVENT_STA_AUTHMODE_CHANGE, QHAL_WIFI_EVENT_STA_AUTHMODE_CHANGE},
    {QL_SYSTEM_EVENT_STA_GTK_REKEY,       QHAL_WIFI_EVENT_STA_GTK_REKEY},
    {QL_SYSTEM_EVENT_STA_GOT_IP,          QHAL_WIFI_EVENT_STA_GOT_IP},
    {QL_SYSTEM_EVENT_STA_LOST_IP,         QHAL_WIFI_EVENT_STA_LOST_IP},     
    {QL_SYSTEM_EVENT_STA_4WAY_HS_FAIL,    QHAL_WIFI_EVENT_STA_4WAY_HS_FAIL}, 
    {QL_SYSTEM_EVENT_STA_WPS_ER_SUCCESS,  QHAL_WIFI_EVENT_STA_WPS_ER_SUCCESS}, 
    {QL_SYSTEM_EVENT_STA_WPS_ER_FAILED,   QHAL_WIFI_EVENT_STA_WPS_ER_FAILED}, 
    {QL_SYSTEM_EVENT_STA_WPS_ER_TIMEOUT,  QHAL_WIFI_EVENT_STA_WPS_ER_TIMEOUT}, 
    {QL_SYSTEM_EVENT_STA_WPS_ER_PIN,      QHAL_WIFI_EVENT_STA_WPS_ER_PIN}, 
    {QL_SYSTEM_EVENT_STA_SAE_AUTH_FAIL,   QHAL_WIFI_EVENT_STA_SAE_AUTH_FAIL},
    {QL_SYSTEM_EVENT_AP_START,            QHAL_WIFI_EVENT_AP_START}, 
    {QL_SYSTEM_EVENT_AP_STOP,             QHAL_WIFI_EVENT_AP_STOP}, 
    {QL_SYSTEM_EVENT_AP_STACONNECTED,     QHAL_WIFI_EVENT_AP_STACONNECTED}, 
    {QL_SYSTEM_EVENT_AP_STADISCONNECTED,  QHAL_WIFI_EVENT_AP_STADISCONNECTED}, 
    {QL_SYSTEM_EVENT_AP_STAIPASSIGNED,    QHAL_WIFI_EVENT_AP_STAIPASSIGNED}, 
    {QL_SYSTEM_EVENT_AP_PROBEREQRECVED,   QHAL_WIFI_EVENT_AP_PROBEREQRECVED}, 
};

static ql_sys_err_t qhal_wifi_state_cb(void* ctx,ql_system_event_t *event)
{
    static qint32_t last_event = -1;
    if(last_event == event->event_id)
    {
        return 0;
    }
    if(NULL != wifi_event_cb)
    {

        Qhal_log_output("event->event_id:%d \r\n",event->event_id);
        if(event->event_id != QL_SYSTEM_EVENT_STA_DISCONNECTED)
        {
            quint16_t i=0;
            for(i = 0;i<sizeof(wifi_event_map)/sizeof(wifi_event_map[0]);i++)
            {
                if(wifi_event_map[i].ql_event == event->event_id)
                {
                    Qhal_log_output("wifi_event_cb %s,%d:%d\r\n",__func__,i,wifi_event_map[i].ql_event);
                    wifi_event_cb(wifi_event_map[i].qhal_event);
                    break;
                }
            }
        }
        else
        {
            Qhal_log_output("disconnected.reason:%d \r\n",event->event_info.disconnected.reason);
            switch (event->event_info.disconnected.reason)
            {
                case WIFI_REASON_BEACON_LOST:
                    wifi_event_cb(QHAL_WIFI_EVENT_STA_BEACON_LOST);
                break;
                case WIFI_REASON_WRONG_PASSWORD:
                    wifi_event_cb(QHAL_WIFI_EVENT_STA_PWD_ERROR);
                break;

                case WIFI_REASON_NO_AP_FOUND:
                    wifi_event_cb(QHAL_WIFI_EVENT_STA_SCAN_NO_AP);
                break;

                case WIFI_REASON_STA_REQ_ASSOC_WITHOUT_AUTH:
                    wifi_event_cb(QHAL_WIFI_EVENT_STA_ASSOC_FULL);
                break;

                default:
                    wifi_event_cb(QHAL_WIFI_EVENT_STA_DISCONNECTED);
                break;
            }

        }
    }
    last_event  = event->event_id;

    return 0;
}
oprt_ret Qhal_wifi_setEventCb(Qhal_wifi_eventCb_f cb)
{
    wifi_event_cb = cb;
    int ret = ql_wlan_status_register_cb(qhal_wifi_state_cb);
    if(0 != ret)
    {
        Qhal_log_output("Qhal_wifi_setEventCb failed ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}

oprt_ret Qhal_wifi_setCurChannel(quint8_t chan)
{
    qint32_t status;
    if ((chan > 14) || (chan < 1))
    {
        return OPRT_INVALID_PARM;
    }
    status = ql_wlan_set_channel(chan);
    if (status)
    {
        return OPRT_COM_ERROR;
    }
    else
    {
        return OPRT_OK;
    }

    return OPRT_OK;
}

oprt_ret Qhal_wifi_getCurChannel(quint8_t *chan)
{
    if (NULL == chan)
    {
        return OPRT_INVALID_PARM;
    }
    
    *chan = (qint32_t)ql_wlan_get_channel();
    if(chan == NULL)
    {
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}



oprt_ret Qhal_wifi_getIp(Qhal_wifi_interface_e interface, Qhal_wifi_ip_t *ip)
{
    ql_ip_status_s wNetConfig = {0};

    if (NULL == ip)
    {
        return OPRT_INVALID_PARM;
    }
    int ret = ql_wlan_get_ip_status(&wNetConfig, QHAL_WIFI_IF_STATION==interface?QL_STATION:QL_SOFT_AP);
    if (0 != ret)
    {
        Qhal_log_output("ql_wlan_get_ip_status fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    strcpy((char *)ip->ip,wNetConfig.ip);
    strcpy((char *)ip->gw,wNetConfig.gate);
    strcpy((char *)ip->mask,wNetConfig.mask);
    return OPRT_OK;
}


oprt_ret Qhal_wifi_getMac(Qhal_wifi_interface_e interface, quint8_t *mac)
{
    quint8_t dev_mac[MAC_LENGTH] = {0};
    
    if (NULL == mac)
    {
        return OPRT_INVALID_PARM;
    }
    bk_get_mac(dev_mac,MAC_TYPE_BASE);
    Qhal_log_output("MACADDRESS:%02x:%02x:%02x:%02x:%02x:%02x\r\n",dev_mac[0],dev_mac[1],dev_mac[2],dev_mac[3],dev_mac[4],dev_mac[5]);
    
    memmove(mac,dev_mac,MAC_LENGTH);

    return OPRT_OK;
}

oprt_ret Qhal_wifi_setWorkMode(Qhal_wifi_workMode_e mode)
{
    switch (mode)
    {
    case QHAL_WIFI_WORK_MODE_POWERDOWN:
        break;

    case QHAL_WIFI_WORK_MODE_SNIFFER:
        ql_wlan_stop_monitor();
        break;

    case QHAL_WIFI_WORK_MODE_STATION:
        ql_wlan_stop(QL_STATION);
        break;

    case QHAL_WIFI_WORK_MODE_SOFTAP:
        ql_wlan_stop(QL_SOFT_AP);
        break;

    case QHAL_WIFI_WORK_MODE_STATIONAP:
        ql_wlan_stop(QL_SOFT_AP);
        ql_wlan_stop(QL_STATION);
        break;

    default:
        break;
    }

    return OPRT_OK;
}


