/**
 * @file qhal_semaphore.h
 * @version 0.0.1
 * @date 2023.03.02
 * @brief the implements of os semaphore
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_SEMAPHORE_H__
#define __QHAL_SEMAPHORE_H__

#include "qhal_types.h"
#include "qhal_os_define.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define QHAL_SEM_WAIT_FOREVER 0xFFFFFFFF /**< Semaphore wait forever timeout value */

    /**
     * @brief Create and initialize semaphore
     * @param[out] handle Pointer to store the semaphore handle
     * @param[in] sem_cnt Initial count of the semaphore
     * @param[in] sem_max Maximum count of the semaphore
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for creating and initializing a semaphore for thread synchronization.
     *       The initial count specifies how many resources are available initially.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_semaphore_init(Qhal_sem_t *handle, quint32_t sem_cnt, quint32_t sem_max);

    /**
     * @brief Wait for semaphore
     * @param[in] handle Semaphore handle
     * @param[in] timeout Wait timeout in milliseconds, QHAL_SEM_WAIT_FOREVER means wait until semaphore is available
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for waiting to acquire a semaphore.
     *       If the semaphore count is greater than zero, it is decremented and the function returns immediately.
     *       If the semaphore count is zero, the calling thread will block until the semaphore becomes available
     *       or the timeout expires.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_semaphore_wait(Qhal_sem_t handle, quint32_t timeout);

    /**
     * @brief Post (release) semaphore
     * @param[in] handle Semaphore handle
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for releasing a semaphore, incrementing its count.
     *       If there are threads waiting for the semaphore, one of them will be unblocked.
     *       The semaphore count will not exceed the maximum count specified during initialization.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_semaphore_post(Qhal_sem_t handle);

    /**
     * @brief Release semaphore
     * @param[in] handle Semaphore handle
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for releasing and destroying a semaphore, freeing associated resources.
     *       All threads waiting on the semaphore will be unblocked and receive an error code.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_semaphore_release(Qhal_sem_t handle);

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_SEMAPHORE_H__ */