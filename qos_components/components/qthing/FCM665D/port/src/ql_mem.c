/**
 * @file ql_mem.c
 * @author ZhangYuanyuan (yuan.zhang@quectel.com)
 * @brief 
 * @version 0.1
 * @date 2024-04-25
 * 
 * Copyright (c) 2024, Quectel Wireless Solutions Co., Ltd. All rights reserved. Quectel Wireless Solutions Proprietary and Confidential.
 * 
 */
#include "ql_mem.h"
#include "FreeRTOS.h"
#include <os/mem.h>

// #if 1//CONFIG_PROJECT_BEKEN_WSS
// #define QL_MEM_USE_PSRAM
// #endif

/**
 * @brief 
 * 
 * @param ptr 
 * @return VOID 
 */
VOID ql_free(VOID *ptr)
{
	#ifdef QL_MEM_USE_PSRAM
	psram_free(ptr);
	#else
	os_free(ptr);
	#endif // QL_MEM_USE_PSRAM
}

/**
 * @brief 
 * 
 * @param ptr 
 * @param size 
 * @return VOID* 
 */
VOID *ql_realloc(VOID *ptr, UINT64 size)
{
	#ifdef QL_MEM_USE_PSRAM
	return bk_psram_realloc(ptr, size);
	#else
    return os_realloc(ptr, size);
	#endif // QL_MEM_USE_PSRAM
}

/**
 * @brief 
 * 
 * @param ptr 
 * @param c 
 * @param n 
 * @return VOID* 
 */
VOID *ql_memset(VOID *ptr, UINT16 c, UINT64 n)
{
    return os_memset(ptr, c, n);
}

/**
 * @brief 
 * 
 * @param dest 
 * @param src 
 * @param n 
 * @return VOID* 
 */
VOID *ql_memcpy(VOID *dest, const VOID *src, UINT64 n)
{
    return os_memcpy(dest, src, n);
}

/**
 * @brief 
 * 
 * @param size 
 * @return VOID* 
 */
VOID *ql_malloc(UINT64 size)
{
	#ifdef QL_MEM_USE_PSRAM
	return psram_malloc(size);
	#else
    return os_malloc(size);
	#endif // QL_MEM_USE_PSRAM
}

/**
 * @brief 
 * 
 * @param dest 
 * @param src 
 * @param n 
 * @return VOID* 
 */
VOID *ql_memmove(VOID *dest, const VOID *src, UINT64 n)
{
    return os_memmove(dest, src, n);
}

/**
 * @brief 
 * 
 * @param str1 
 * @param str2 
 * @param n 
 * @return INT32 
 */
INT32 ql_memcmp(const VOID *str1, const VOID *str2, UINT64 n)
{
    return os_memcmp(str1, str2, n);
}
