/**
 * @file qhal_mutex.h
 * @version 0.0.1
 * @date 2023.03.02
 * @brief the implements of os mutex
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_MUTEX_H__
#define __QHAL_MUTEX_H__

#include "qhal_types.h"
#include "qhal_os_define.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Create and initialize mutex
     * @param[out] pMutexHandle Pointer to store the mutex handle
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used to create and initialize a mutex for thread synchronization.
     *       The mutex is created in an unlocked state.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_mutex_init(Qhal_mutex_t *pMutexHandle);

    /**
     * @brief Lock mutex
     * @param[in] pMutexHandle Mutex handle
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used to lock a mutex. If the mutex is already locked by another thread,
     *       the calling thread will block until the mutex becomes available.
     *       The same thread can lock the mutex multiple times (recursive locking).
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_mutex_lock(Qhal_mutex_t pMutexHandle);

    /**
     * @brief Unlock mutex
     * @param[in] pMutexHandle Mutex handle
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used to unlock a mutex. The mutex must be unlocked by the same thread
     *       that locked it. If the mutex was locked multiple times by the same thread, it must
     *       be unlocked the same number of times before it becomes available to other threads.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_mutex_unlock(Qhal_mutex_t pMutexHandle);

    /**
     * @brief Release mutex
     * @param[in] pMutexHandle Mutex handle
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used to release and destroy a mutex, freeing associated resources.
     *       The mutex must be unlocked before it can be released.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_mutex_release(Qhal_mutex_t pMutexHandle);

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_MUTEX_H__ */