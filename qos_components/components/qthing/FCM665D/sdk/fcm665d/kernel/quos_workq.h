#ifndef __QUOS_WORKQ_H__
#define __QUOS_WORKQ_H__
#include "qhal_types.h"
#include "qhal_sdk_config.h"
#include "qhal_mutex.h"
#include "quos_errorCode.h"
#ifdef __cplusplus
extern "C"
{
#endif

	/**
	 * Quos_workqCb_f is a callback function type for handling work items in a queue.
	 *
	 * @param arg A pointer to the input parameter of the callback function. The specific type should be determined according to the actual context.
	 * @param argLen The length of the input parameter, used to indicate the size of the parameter for memory safety.
	 */
	typedef void (*Quos_workqCb_f)(const void *arg, quint32_t argLen);

	/**
	 * @brief Posts a task to the work queue.
	 *
	 * This function is used to add a task to the work queue. It first checks if the callback function pointer is valid,
	 * then checks if the mutex has been initialized. If not, it registers the kernel and initializes the mutex.
	 * After that, it allocates memory for the task node and copies the task parameters. Finally, it locks the mutex,
	 * adds the task node to the work queue, unlocks the mutex, and resumes the kernel to process the new task.
	 *
	 * @param arg Pointer to the task parameter. If the task does not require parameters, this value is NULL.
	 * @param len Length of the task parameter. If the task does not require parameters, this value is 0.
	 * @param cb Callback function pointer for the task. This parameter must not be NULL.
	 * @return oprt_ret Returns the operation result. If the operation is successful, returns OPRT_OK; otherwise, returns the corresponding error code.
	 */
	oprt_ret Quos_workqPost(void *arg, quint32_t len, Quos_workqCb_f eventCB);

#ifdef __cplusplus
}
#endif

#endif /*__QUOS_WORKQ_H__ */
