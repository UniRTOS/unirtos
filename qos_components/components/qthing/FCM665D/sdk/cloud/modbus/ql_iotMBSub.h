#ifndef __QIOT_MB_SUB_H__
#define __QIOT_MB_SUB_H__
#include "quos_config.h"
#if (1 == CONFIG_CLOUD_ENABLE_MODBUS && 1 == CONFIG_CLOUD_ENABLE_GATEWAY)

qbool Ql_iotMBSubInit(void);
qbool Ql_iotMBSubDkGenerate(char *dk, quint16_t port, quint16_t addr);
qbool Ql_iotMDSubDsExtract(char *subPk, char *subDk, char *subDs);
qbool Ql_iotMBSubDataSend(const char *subPk, const char *subDk, const void *ttlvHead);
qbool Ql_iotMBSubGetDevInfo(quint16_t port, quint16_t addr, char **subPk, char **subDk);
qbool Ql_iotMBSubDeauth(char *subPk, char *subPs, char *subDk, char *subDs);
qbool Ql_iotMBSubDeauthListClean(void);
void Ql_iotMBSubDevOnlineEventHandle(const void *arg, const quint8_t *value, quint32_t len);
#endif/*CONFIG_CLOUD_ENABLE_MODBUS && CONFIG_CLOUD_ENABLE_GATEWAY */
#endif/*__QIOT_MB_SUB_H__ */