/**
 * @file qhal_thread.h
 * @version 0.0.1
 * @date 2023.03.02
 * @brief the implements of os thread
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_THREAD_H__
#define __QHAL_THREAD_H__

#include "qhal_types.h"
#include "qhal_os_define.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Thread priority levels
     */
    typedef enum
    {
        QHAL_THREAD_PRIO_HIGH = 0, /**< High priority thread */
        QHAL_THREAD_PRIO_MIDHIGH,  /**< Medium-high priority thread */
        QHAL_THREAD_PRIO_MID,      /**< Medium priority thread */
        QHAL_THREAD_PRIO_MIDLOW,   /**< Medium-low priority thread */
        QHAL_THREAD_PRIO_LOW       /**< Low priority thread */
    } Qhal_threadPrio_e;

    /**
     * @brief Create and start a new thread
     * @param[out] thread Pointer to store the thread handle
     * @param[in] name Name of the thread (used for identification and debugging)
     * @param[in] stack_size Stack size for the thread in bytes
     * @param[in] priority Priority level of the thread (see Qhal_threadPrio_e)
     * @param[in] func Thread entry function (main function to be executed by the thread)
     * @param[in] arg Argument to be passed to the thread function (can be NULL)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for creating and starting a new thread.
     *       The thread starts executing immediately after creation.
     *       The thread handle can be used with other thread functions.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_thread_create(Qhal_thread_t *thread,
                                char *name,
                                quint32_t stack_size,
                                Qhal_threadPrio_e priority,
                                Qhal_threadFunc_f func,
                                void *arg);

    /**
     * @brief Terminate thread and release thread resources
     * @param[in] thread Thread handle
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used to terminate a thread and release its resources.
     *       The thread should not be using any resources that other threads depend on.
     *       After calling this function, the thread handle should not be used.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_thread_release(Qhal_thread_t thread);

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_THREAD_H__ */