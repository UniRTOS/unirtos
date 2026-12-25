/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : the implements of event
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/
#ifndef __QUOS_EVENT_H__
#define __QUOS_EVENT_H__
#include "qhal_types.h"
#include "qhal_sdk_config.h"
#include "qhal_mutex.h"
#include "quos_errorCode.h"
#ifdef __cplusplus
extern "C"
{
#endif

	/**
	 * Callback function type for handling events.
	 *
	 * @param event The event identifier, indicating the type of event that occurred.
	 * @param arg A pointer to the event-specific data. The content and type depend on the event.
	 * @param len The length of the data pointed to by arg, specifying the size of the event data in bytes.
	 */
	typedef void (*Quos_eventCb_f)(qint32_t event, const void *arg, quint32_t len);

	/**
	 * @brief Register event callback functions
	 *
	 * This function is used to register callback functions for specific events. It first checks if the mutex is initialized,
	 * if not, it attempts to register the event processing task and initialize the mutex. Then it locks the mutex and iterates
	 * through the event array, attempting to find or create an event handle for each event, and finally registers the callback
	 * function to the event handle.
	 *
	 * @param eventArray Array of events to register
	 * @param eventCnt Number of events
	 * @param eventCb Callback function pointer
	 * @return oprt_ret Returns the operation result
	 */
	oprt_ret Quos_eventCbReg(const qint32_t eventArray[], quint32_t eventCnt, Quos_eventCb_f eventCb);

	/**
	 * @brief Register immediate event callback functions
	 *
	 * This function is used to register callback functions that execute immediately when the event is posted,
	 * without going through the task queue.
	 *
	 * @param eventArray Array of events to register
	 * @param eventCnt Number of events
	 * @param eventCb Callback function pointer
	 * @return oprt_ret Returns the operation result
	 */
	oprt_ret Quos_eventCbRegImmediate(const qint32_t eventArray[], quint32_t eventCnt, Quos_eventCb_f eventCb);

	/**
	 * Posts an event message to the system event queue.
	 *
	 * This function dynamically allocates memory to create an event message node, copies the event and its arguments into the node,
	 * and then locks the mutex to add the node to the tail of the event message queue. After unlocking the mutex,
	 * it resumes the kernel to process the new event.
	 *
	 * @param event The event identifier to post.
	 * @param arg A pointer to the event argument. If no argument is needed for the event, this parameter can be NULL.
	 * @param len The length of the event argument in bytes. This parameter is ignored if arg is NULL.
	 * @return Returns OPRT_OK if the event is successfully posted, or OPRT_MALLOC_FAILED if memory allocation fails.
	 */
	oprt_ret Quos_eventPost(qint32_t event, const void *arg, quint32_t len);
#ifdef __cplusplus
}
#endif

#endif /* __QUOS_EVENT_H__ */