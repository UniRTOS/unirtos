/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.05.18
 * @brief : the implements of memory
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/
#ifndef __QUOS_MEMORY_H__
#define __QUOS_MEMORY_H__
#include "qhal_types.h"
#include "qhal_sdk_config.h"
#include "qhal_memory.h"
#ifdef __cplusplus
extern "C"
{
#endif

#ifndef CONFIG_KERNEL_ENABLE_MEMPOOL
#define CONFIG_KERNEL_ENABLE_MEMPOOL 0
#endif
#ifndef CONFIG_KERNEL_ENABLE_MEMCHK
#define CONFIG_KERNEL_ENABLE_MEMCHK 0
#endif

	void *quos_realloc(void *ptr, quint32_t newLen, const char *funName, qint32_t line);
	void *quos_calloc(quint32_t num, quint32_t size, const char *funName, qint32_t line);
	void quos_free(void *ptr, const char *funName, qint32_t line);

/**
 * @brief Reallocates memory block size for a previously allocated memory.
 *
 * This function attempts to reallocate the memory block pointed by ptr to a new size specified by newLen.
 * If the memory pool and memory check features are enabled, it will use the corresponding functions for reallocation
 * and update the memory check records. If not enabled, it will use the standard reallocation function and ignore
 * the function name and line number information.
 *
 * @param ADDR Pointer to the previously allocated memory.
 * @param LEN New size of the memory block.
 * @return void* Pointer to the reallocated memory block, or NULL if the reallocation fails.
 */
#define QUOS_REALLOC(ADDR, LEN) quos_realloc(ADDR, LEN, __FUNCTION__, __LINE__)

/**
 * @brief Allocates memory for an array of elements, setting the memory to zero, and performs memory checks if enabled.
 *
 * This function is a wrapper for memory allocation, designed to provide additional functionality such as memory checking
 * and tracking the file and line number where the allocation occurred. It is particularly useful for debugging and
 * maintaining memory integrity in systems where memory management is critical.
 *
 * @param LEN The size of each element in bytes.
 * @return void* A pointer to the allocated memory, or NULL if the allocation failed.
 */
#define QUOS_CALLOC(LEN) quos_calloc(LEN, 1, __FUNCTION__, __LINE__)

/**
 * Frees the memory allocated for a pointer, with additional functionality for memory pool and memory check.
 *
 * This function is designed to safely free a given pointer. It includes handling for cases where memory pool or memory check features are enabled,
 * ensuring proper resource management according to the configuration.
 *
 * @param ADDR The pointer to the memory to be freed.
 *
 * Note: Regardless of the configuration, this function ensures that the pointer is not NULL before attempting to free it.
 */
#define QUOS_FREE(ADDR) quos_free(ADDR, __FUNCTION__, __LINE__)

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_MEMORY_H__ */