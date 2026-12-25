/**
 * @file qhal_timer.h
 * @version 0.0.1
 * @date 2023.03.08
 * @brief Timer HAL driver interface
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_TIMER_H__
#define __QHAL_TIMER_H__

#include "qhal_types.h"
#include "qhal_driver_define.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Timer operation modes
     */
    typedef enum
    {
        QHAL_TIMER_MODE_ONCE = 0, /**< One-shot timer mode (not supported) */
        QHAL_TIMER_MODE_PERIOD    /**< Periodic timer mode */
    } Qhal_timerMode_e;

    /**
     * @brief Timer interrupt service routine callback function type
     * @param[in] args Pointer to user-defined arguments
     */
    typedef void (*Qhal_timerIsrCb_f)(void *args);

    /**
     * @brief Timer configuration structure
     */
    typedef struct
    {
        Qhal_timerMode_e mode; /**< Timer operation mode (periodic or one-shot) */
        Qhal_timerIsrCb_f cb;  /**< Timer callback function to be invoked on expiration */
        void *args;            /**< Arguments to pass to the callback function */
    } Qhal_timerCfg_t;

    /**
     * @brief Initialize timer with specified configuration
     * @param[in] timer_id Timer ID
     * @param[in] cfg Pointer to timer configuration structure
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function must be called before any other timer operations
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_timer_init(Qhal_timerNum_e timer_id, Qhal_timerCfg_t *cfg);

    /**
     * @brief Start timer
     * @param[in] timer_id Timer ID
     * @param[in] us Time interval in microseconds
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function starts the timer with the specified interval
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_timer_start(Qhal_timerNum_e timer_id, quint32_t us);

    /**
     * @brief Stop timer
     * @param[in] timer_id Timer ID
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function stops the timer if it is running
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_timer_stop(Qhal_timerNum_e timer_id);

    /**
     * @brief Deinitialize timer
     * @param[in] timer_id Timer ID
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function releases timer resources and should be called when timer is no longer needed
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_timer_deinit(Qhal_timerNum_e timer_id);

    /**
     * @brief Get current timer interval
     * @param[in] timer_id Timer ID
     * @param[out] us Pointer to store the current timer interval in microseconds
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function retrieves the currently configured timer interval
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_timer_get(Qhal_timerNum_e timer_id, quint32_t *us);

    /**
     * @brief Set timer timeout interval
     * @param[in] timer_id Timer ID
     * @param[in] us Timer interval in microseconds
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function sets the timer interval but does not start the timer
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_timer_setTimeout(Qhal_timerNum_e timer_id, quint32_t us);

#ifdef __cplusplus
} // extern "C"
#endif /* __cplusplus */

#endif /* __QHAL_TIMER_H__ */