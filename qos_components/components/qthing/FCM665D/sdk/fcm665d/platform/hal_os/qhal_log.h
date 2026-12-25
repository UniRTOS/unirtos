/**
 * @file qhal_log.h
 * @version 0.0.1
 * @date 2023.03.02
 * @brief the implements of os output
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_LOG_H__
#define __QHAL_LOG_H__

#include "qhal_types.h"
#include "qhal_os_define.h"

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * @brief Output log information
 * @param[in] format Log format string (same as printf format)
 * @param[in] ... Variable arguments for format string
 * @note This API is used for outputting log information
 *       The function supports printf-style formatting
 *       Example usage: Qhal_log_output("Value: %d, String: %s\n", 42, "Hello");
 * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
 */
#ifndef Qhal_log_output
    void Qhal_log_output(const char *format, ...);
#endif

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_LOG_H__ */