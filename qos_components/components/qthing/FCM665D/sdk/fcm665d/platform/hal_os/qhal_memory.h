/**
 * @file qhal_memory.h
 * @version 0.0.1
 * @date 2023.03.02
 * @brief the implements of os memory
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_MEMORY_H__
#define __QHAL_MEMORY_H__

#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Reallocate memory
     * @param[in] ptr Pointer to the previously allocated memory block
     * @param[in] size New size of the memory block in bytes
     * @return Pointer to the reallocated memory block on success, NULL on failure
     * @note This function changes the size of the memory block pointed to by ptr.
     *       The contents of the memory block will be unchanged in the range from
     *       the start of the block up to the minimum of the old and new sizes.
     *       If ptr is NULL, the function behaves like malloc(size).
     *       If size is zero, the function behaves like free(ptr).
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    void *Qhal_mem_realloc(void *ptr, quint32_t size);

    /**
     * @brief Allocate memory
     * @param[in] size Size of the memory block to allocate in bytes
     * @return Pointer to the allocated memory block on success, NULL on failure
     * @note This function allocates a block of size bytes of memory and returns
     *       a pointer to the beginning of the block. The content of the newly
     *       allocated block is not initialized.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    void *Qhal_mem_malloc(quint32_t size);

    /**
     * @brief Free allocated memory
     * @param[in] ptr Pointer to the memory block to be freed
     * @note This function deallocates the memory block pointed to by ptr.
     *       The ptr must have been returned by a previous call to Qhal_mem_malloc()
     *       or Qhal_mem_realloc(). If ptr is NULL, no operation is performed.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    void Qhal_mem_free(void *ptr);

    /**
     * @brief Get system free heap size
     * @return Available free heap size in bytes
     * @note This function returns the amount of free memory available in the heap.
     *       This value can be used to determine if a memory allocation request can be fulfilled.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    quint32_t Qhal_mem_getFreeHeapSize(void);

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_MEMORY_H__ */