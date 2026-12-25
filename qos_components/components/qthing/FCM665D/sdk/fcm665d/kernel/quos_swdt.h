/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : the implements of software watchdog
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/

#ifndef __QUOS_SWDT_H__
#define __QUOS_SWDT_H__
#include "qhal_types.h"
#include "qhal_sdk_config.h"
#include "qhal_system.h"
#include "qhal_watchdog.h"
#include "qhal_timer.h"
#include "qhal_mutex.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Initializes the software watchdog timer.
     *
     * This function initializes the software watchdog timer with the specified timeout in milliseconds.
     * It sets up the necessary hardware and software resources for the watchdog timer to function.
     *
     * @param feed_ms The feed interval in milliseconds for the watchdog timer.
     * @param timeout_ms The timeout duration in milliseconds for the watchdog timer.
     * @return oprt_ret Operation result code, OPRT_OK on success, or an error code on failure.
     */
	oprt_ret Quos_swdtInit(quint32_t feed_ms, quint32_t timeout_ms);

    /**
     * @brief Creates a software watchdog timer.
     *
     * This function initializes a software watchdog timer with the specified timeout in milliseconds.
     * It allocates memory for the watchdog structure and sets the initial reset count to zero.
     *
     * @param timeout_ms The timeout duration in milliseconds for the watchdog timer.
     * @return void* Pointer to the created watchdog timer structure, or NULL if memory allocation fails.
     */
    void *Quos_swdtCreate(quint32_t timeout_ms);

    /**
     * @brief Deletes or releases resources associated with the specified SWDT file descriptor.
     *
     * This function is responsible for cleaning up or deallocating any resources
     * tied to the provided file descriptor for the software watchdog timer (SWDT).
     *
     * @param fd Pointer to the SWDT file descriptor to be deleted or released.
     */
    void Quos_swdtDelete(void *fd);

    /**
     * @brief Feeds the watchdog timer to prevent it from resetting the system.
     *
     * This function resets the reset count of the watchdog timer to zero, effectively feeding the watchdog.
     * It ensures that the watchdog does not trigger a system reset as long as it is fed within the timeout period.
     *
     * @param fd Pointer to the watchdog timer structure.
     * @return oprt_ret Operation result code, OPRT_OK on success, or an error code on failure.
     */
    oprt_ret Quos_swdtFeed(void *fd);

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_SWDT_H__ */
