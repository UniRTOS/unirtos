/**
 * @file qhal_watchdog.h
 * @version 0.0.1
 * @date 2023.03.08
 * @brief Watchdog HAL driver interface
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_WATCHDOG_H__
#define __QHAL_WATCHDOG_H__

#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Watchdog configuration structure
     */
    typedef struct
    {
        quint32_t interval_ms; /**< Watchdog timeout interval in milliseconds */
    } Qhal_wdogCfg_t;

    /**
     * @brief Initialize watchdog with specified configuration
     * @param[in] cfg Pointer to watchdog configuration structure
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function initializes and starts the watchdog timer.
     *       The watchdog must be refreshed periodically before the timeout interval expires,
     *       otherwise the system will be reset.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_watchdog_init(Qhal_wdogCfg_t *cfg);

    /**
     * @brief Deinitialize watchdog
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function stops the watchdog timer and releases related resources.
     *       After calling this function, the watchdog will no longer trigger system resets.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_watchdog_deinit(void);

    /**
     * @brief Refresh (feed) the watchdog
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function resets the watchdog timer countdown.
     *       It should be called periodically at intervals shorter than the configured timeout
     *       to prevent the watchdog from triggering a system reset.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_watchdog_refresh(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __QHAL_WATCHDOG_H__ */