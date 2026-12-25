/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : the implements of swTimer
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/
#ifndef __QUOS_SWTIMER_H__
#define __QUOS_SWTIMER_H__
#include "qhal_types.h"
#include "qhal_sdk_config.h"
#include "qhal_mutex.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define SWT_SUSPEND ((quint32_t) - 1)
#define SWT_FOREVER ((quint32_t) - 1)

#define SWT_ONE_MSEC (1)
#define SWT_ONE_SECOND (1000 * SWT_ONE_MSEC)
#define SWT_ONE_MINUTE (60 * SWT_ONE_SECOND)
#define SWT_ONE_HOUR (60 * SWT_ONE_MINUTE)
#define SWT_ONE_DAY (24 * SWT_ONE_HOUR)

	typedef void (*Quos_swTimerCb_f)(void *swTimerP);

	/**
	 * Starts a software timer.
	 *
	 * This function initializes and starts a software timer. If the timer already exists, it updates the timer's parameters.
	 * If the timer does not exist, it creates a new timer and adds it to the timer list.
	 *
	 * @param swTimerP Pointer to the software timer pointer, used to receive the created or updated timer.
	 * @param name Name of the timer, for identification and debugging.
	 * @param timeout Timeout value of the timer in milliseconds.
	 * @param repeat Number of repetitions for the timer. 0 means infinite repetition.
	 * @param timeoutCb Callback function to be executed when the timer expires.
	 * @param param Parameter passed to the callback function.
	 *
	 * @return Returns the operation result. OPRT_OK indicates success, other values indicate failure.
	 */
	oprt_ret Quos_swTimerStart(void **swTimerP, const char *name, quint32_t timeout, quint32_t repeat, const Quos_swTimerCb_f timeoutCb, void *param);

	/**
	 * Deletes a software timer.
	 *
	 * This function is responsible for deleting a software timer object. It first logs the deletion operation,
	 * then locks a mutex to ensure thread safety. It checks if the timer exists, logs some debug information,
	 * and proceeds to delete the timer by removing it from the timer list and freeing its memory. After deletion,
	 * it resumes the kernel and logs the current state of all timers.
	 *
	 * @param swTimerP A pointer to the software timer object to be deleted.
	 */
	void Quos_swTimerDelete(void *SWTimerP);

	/**
	 * Sets the timeout for a software timer.
	 *
	 * This function is used to set the timeout period for a specified software timer object. If the timer is currently active,
	 * it updates the timer's end time based on the current system time and the new timeout value.
	 *
	 * @param swTimerP A void pointer pointing to the software timer object.
	 * @param timeout The new timeout value for the software timer, in milliseconds.
	 *
	 * Note: This function assumes that the input pointer swTimerP is valid and points to a correctly initialized software timer object.
	 *       The Quos_timeAddMs and Quos_timeGetSystem functions are used to calculate the new end time, ensuring the timer's proper operation.
	 */
	void Quos_swTimerSetTimeout(void *swTimerP, quint32_t timeout);

	/**
	 * @brief Retrieves the timeout value of a software timer.
	 *
	 * This function acquires a mutex to ensure thread safety, then checks if the
	 * specified software timer is active. If the timer is active, it retrieves the
	 * timeout value from the timer object. After releasing the mutex, it logs the
	 * operation and returns the timeout value.
	 *
	 * @param swTimerP A pointer to the software timer object.
	 * @return quint32_t The timeout value of the software timer. If the timer is
	 *         suspended, it returns the constant SWT_SUSPEND.
	 */
	quint32_t Quos_swTimerGetTimeout(void *swTimerP);

	/**
	 * @brief Set the repeat count for a software timer.
	 *
	 * This function sets the number of times a software timer should repeat. If the repeat count is set to 0, the timer will repeat indefinitely.
	 *
	 * @param swTimerP Pointer to the software timer object.
	 * @param repeat The number of times the timer should repeat. Set to 0 for indefinite repetition.
	 */
	void Quos_swTimerSetRepeat(void *swTimerP, quint32_t repeat);

	/**
	 * @brief Get the repeat count of a software timer
	 *
	 * This function retrieves the repeat count configuration of the specified software timer.
	 * It first locks the mutex to ensure atomicity of the operation, then checks if the timer
	 * exists and retrieves its repeat count, finally unlocks the mutex and returns the repeat count.
	 *
	 * @param swTimerP Pointer to the software timer
	 * @return quint32_t The repeat count of the timer
	 */
	quint32_t Quos_swTimerGetRepeat(void *swTimerP);

	/**
	 * @brief Sets the parameters for a software timer.
	 *
	 * This function is used to set the parameters for a software timer. It first logs the software timer and parameter information,
	 * then locks the mutex for thread safety. After that, it casts the void pointer to a Quos_swtimer_t type pointer.
	 * If the software timer is obtained successfully, it updates the timer's parameter and resumes the kernel's operation.
	 *
	 * @param swTimerP Pointer to the software timer.
	 * @param param Pointer to the parameters to be set.
	 */
	void Quos_swTimerSetParam(void *swTimerP, void *param);

	/**
	 * @brief Get the parameter associated with a software timer
	 *
	 * This function retrieves the parameter associated with a specific software timer. It first locks a mutex to ensure thread safety,
	 * then checks if the software timer is valid. If valid, it returns the parameter associated with the timer. Finally, it logs the operation
	 * information of the timer and its parameter.
	 *
	 * @param swTimerP Pointer to the software timer object
	 * @return void* The parameter associated with the software timer, or NULL if the timer is invalid
	 */
	void *Quos_swTimerGetParam(void *swTimerP);

	/**
	 * @brief Get the name of a software timer.
	 *
	 * This function retrieves the name of the software timer specified by the provided pointer.
	 * It ensures that access to the timer data is protected by a mutex to prevent data races.
	 *
	 * @param swTimerP Pointer to the software timer, type void* for flexibility.
	 * @return char* The name of the timer as a string. Returns NULL if the operation fails.
	 */
	char *Quos_swTimerGetName(void *swTimerP);

	/**
	 * @brief Set the callback function for a software timer
	 *
	 * This function is used to set the timeout callback function for a specified software timer.
	 * It first logs the software timer and callback function information, then locks the mutex to ensure thread safety,
	 * checks if the software timer exists, and if so, updates its timeout callback function.
	 *
	 * @param swTimerP Pointer to the software timer
	 * @param timeoutCb Pointer to the timeout callback function
	 */
	void Quos_swTimerSetCb(void *swTimerP, const Quos_swTimerCb_f timeoutCb);

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_SWTIMER_H__ */
