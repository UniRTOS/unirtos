/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.08
 * @brief : the implements of kernel
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/
#ifndef __QUOS_KERNEL_H__
#define __QUOS_KERNEL_H__
#include "qhal_types.h"
#include "qhal_sdk_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define QUOS_TASK_FOREVER 0xFFFFFFFF
	typedef quint32_t (*Quos_kernelTask_f)(void);
	typedef void (*Quos_kernelResume_f)(void);

	/**
	 * Initializes the Quos kernel environment.
	 * This function sets the kernel's resume flag to FALSE and registers a resume callback function.
	 *
	 * @param resumeCB A pointer to a function that will be called upon resuming the kernel.
	 *        This callback allows the kernel to perform specific actions when it resumes execution.
	 */
	void Quos_kernelInit(Quos_kernelResume_f resumeCB);

	/**
	 * Registers a kernel task.
	 *
	 * This function checks if the task already exists in the kernel task table. If it does, it returns OPRT_OK.
	 * If the task does not exist, it attempts to reallocate memory for the task table to accommodate the new task.
	 * If the memory reallocation fails, it returns OPRT_MALLOC_FAILED. Otherwise, it adds the task to the task table.
	 *
	 * @param task A pointer to the kernel task function to be registered.
	 * @return Returns the operation result, OPRT_OK for success, OPRT_MALLOC_FAILED for memory allocation failure.
	 */
	oprt_ret Quos_kernelReg(Quos_kernelTask_f task, const char *name);

	/**
	 * @brief Runs the kernel scheduler to determine the next task to execute.
	 *
	 * This function is the core of the scheduler, responsible for iterating through all tasks,
	 * executing each task's readiness check function, and determining the idle time until the next task execution.
	 * It also updates the resume flag and re-evaluates the idle time based on this flag.
	 *
	 * @return quint32_t Returns the idle time until the next task execution or a special value indicating constant running.
	 */
	quint32_t Quos_kernelRun(void);

	/**
	 * Resumes the kernel execution.
	 *
	 * This function resumes the kernel execution if the kernel resume callback function is set.
	 * It first checks if the resume callback function pointer Quos_kernelResumeCb is not NULL.
	 * If it's not NULL, it calls this callback function.
	 * After calling the callback function or if it's not set, it sets the kernel resume flag Quos_kernelIsResume to TRUE.
	 *
	 * The purpose of this function is to provide a mechanism to resume the kernel operations,
	 * which might be paused or waiting for certain conditions.
	 */
	void Quos_kernelResume(void);

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_KERNEL_H__ */
