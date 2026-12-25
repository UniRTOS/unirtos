#ifndef __QUOS_MQTT_H__
#define __QUOS_MQTT_H__

#include "quos_config.h"
#include "quos_connect.h"

#ifdef __cplusplus
extern "C"
{
#endif
typedef struct
{
    char *topic;
    quint8_t *msg;
    quint16_t msgLen;
    qbool retained;
    quint8_t qos;
} Quos_mqttwill_t;

/**
** @brief : Receive mqtt event callback
** @param [in] chlFd: channel handle
** @param [in] chlFd: OPRT_OK on success. Others on error, please refer to quos_errorCode.h
** @return : none
** @note : none
**/
typedef void (*Quos_mqttEventCb_f)(void *chlFd, oprt_ret event);

/**
** @brief : Receive the published callback
** @param [in] topicName: mqtt publish topic
** @param [in] payload: publish data
** @param [in] payloadlen: publish data len
** @return : none
** @note : none
**/
typedef void (*Quos_mqttPublishRecvCb_f)(char *topicName, quint16_t pkgId, quint8_t *payload, quint32_t payloadlen);

/**
** @brief : Initiate an mqtt connection
** @param [out] chlFdPoint: channel pointer
** @param [in] url: mqtt url
** @param [in] clientID: mqtt client id
** @param [in] username: mqtt client name
** @param [in] password: mqtt client password
** @param [in] keepAlive: keeop alive
** @param [in] topicCount: the number of topics subscribed to
** @param [in] topicString: a list of topics to subscribe to
** @param [in] requestedQoSs: subscribe qos
** @param [in] sslKey: ssl key
** @param [in] eventCB: Receive mqtt event callback
** @param [in] pubRecv: Receive the published callback
** @param [in] pdpcid: pdp context ID
** @return : OPRT_OK on success. Others on error, please refer to quos_errorCode.h
** @note : none
**/
oprt_ret Quos_mqttInit(void **chlFdPoint,
					   quint8_t cid,
                        Quos_urlAnalyze_t urlA,
                    	const char *ip,
						Quos_connectSslKey_t *sslKey,
                        const char *clientID,
                        const char *username,
                        const char *password,
                        quint16_t keepAlive,
                        quint8_t topicCount,
                        char *topicString[],
                        quint8_t requestedQoSs[],
                        Quos_mqttEventCb_f eventCB,
                        Quos_mqttPublishRecvCb_f pubRecv);

/**
** @brief : delete an mqtt connection
** @param [in] chlFd: channel handle
** @return : none
** @note : none
**/
void Quos_mqttDeinit(void *chlFd);

/**
** @brief : Publish a message to the mqtt server
** @param [in] chlFd: channel handle
** @param [in] topic: mqtt topic
** @param [in] qos: mqtt qos
** @param [in] buf: send data
** @param [in] bufLen: send data len
** @param [in] sendCB: the callback function that send result
** @param [in] recvCB: the callback function that receives the reply
** @param [in] isAck: whether it is a reply packet
** @return : OPRT_OK on success. Others on error, please refer to quos_errorCode.h
** @note : none
**/
oprt_ret Quos_mqttPublish(const void *chlFd, char *topic, qint32_t qos, quint16_t pkgId, void *buf, quint16_t bufLen, Quos_socketSendNodeCb_f sendCB, Quos_socketRecvNodeCb_f recvCB, qbool isAck);

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_MQTT_H__ */
