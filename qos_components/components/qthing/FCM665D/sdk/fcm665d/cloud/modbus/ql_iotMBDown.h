#ifndef __QIOT_MB_DOWN_H__
#define __QIOT_MB_DOWN_H__
#include "quos_config.h"

#if (1 == CONFIG_CLOUD_ENABLE_MODBUS)
qbool Ql_iotMBDownInit(quint16_t portList[], quint32_t portNum);
#endif/*CONFIG_CLOUD_ENABLE_MODBUS */
#endif/*__QIOT_MB_DOWN_H__ */
