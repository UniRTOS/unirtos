#ifndef __QTH_NETWORK_H__
#define __QTH_NETWORK_H__

typedef void (*Qth_network_eventCb)(int event, void *arg);
#if(1 == CONFIG_CLOUD_ENABLE_ETHERNET)

typedef enum
{
    QTH_NETWORK_NULL=0,      //未连接
    QTH_NETWORK_WIFI=1,      //已经连接WIFI
    QTH_NETWORK_ETHERNET=2,  //已经连接以太网
    //QTH_NETWORK_BOTH=3,     

}qth_network_channel_type_e;

typedef struct
{
    quint8_t ip[16];
    quint8_t mask[16];
    quint8_t gw[16];
} network_ip_t;




oprt_ret qth_networkGetip(network_ip_t *ip);
void qth_networkManageInit(void);
uint8_t qth_etworkConnectStatusGet(void);
quint8_t qth_networkConnectedTyped(void);
#endif
#endif /*__QTH_NETWORK_H__*/