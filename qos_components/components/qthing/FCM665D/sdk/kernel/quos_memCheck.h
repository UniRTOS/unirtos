/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : the implements of memory check
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/
#ifndef __QUOS_MEMCHECK_H__
#define __QUOS_MEMCHECK_H__
#include "qhal_mutex.h"
#include "qhal_sdk_config.h"
#include "qhal_memory.h"
#include "qhal_system.h"

#ifdef __cplusplus
extern "C"
{
#endif

#ifndef QUOS_MEMCHECK_PRINTF_MAX_PERIOD
#define QUOS_MEMCHECK_PRINTF_MAX_PERIOD (60) /* 60s */
#endif
	
	/**
	 * @brief Initialize memory check module
	 *
	 * This function initializes the memory check module by creating a mutex for thread safety.
	 * It also sets up the memory check timer to periodically print memory usage statistics.
	 *
	 * @return Oprt_ret Operation result code
	  * @retval OPRT_OK Operation successful
	 */
	oprt_ret Quos_memCheckInit(void);

	/**
	 * @brief Add memory check node for dynamic memory allocation tracking
	 *
	 * This function is used to record information about dynamically allocated memory, including the pointer, length, source file, and line number of the allocation.
	 * It helps in tracking memory usage and detecting memory leaks. It achieves this by adding a memory check node to the linked list of memory allocations.
	 *
	 * @param ptr Pointer to the dynamically allocated memory
	 * @param len Length of the allocated memory in bytes
	 * @param funcname Name of the function where the memory allocation occurred
	 * @param line Line number where the memory allocation occurred
	 */
	void Quos_memCheckAdd(void *ptr, quint32_t len, const char *funcname, quint32_t line);

	/**
	 * @brief Function to check and delete a memory node from the memory management system.
	 *
	 * This function first logs the memory address of the node to be deleted, then locks the mutex for thread safety.
	 * It traverses the list of memory nodes, looking for a match with the given pointer.
	 * If a match is found, it removes the node from the list, updates the memory usage statistics, and frees the memory.
	 * Finally, it unlocks the mutex.
	 *
	 * @param ptr Pointer to the memory node to be deleted.
	 */
	void Quos_memCheckDel(void *ptr);

#ifdef __cplusplus
}
#endif
#endif /* __QUOS_MEMCHECK_H__ */