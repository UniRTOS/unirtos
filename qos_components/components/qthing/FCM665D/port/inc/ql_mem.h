/**
 * @file ql_mem.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2023-06-13
 * 
 * @copyright Copyright (c) 2023
 * 
 */

#ifndef __QL_MEM_H
#define __QL_MEM_H

#include "ql_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 
 * 
 * @param ptr 
 * @return VOID 
 */
VOID ql_free(VOID *ptr);

/**
 * @brief 
 * 
 * @param ptr 
 * @param size 
 * @return VOID* 
 */
VOID *ql_realloc(VOID *ptr, UINT64 size);

/**
 * @brief 
 * 
 * @param ptr 
 * @param c 
 * @param n 
 * @return VOID* 
 */
VOID *ql_memset(VOID *ptr, UINT16 c, UINT64 n);

/**
 * @brief 
 * 
 * @param dest 
 * @param src 
 * @param n 
 * @return VOID* 
 */
VOID *ql_memcpy(VOID *dest, const VOID *src, UINT64 n);

/**
 * @brief 
 * 
 * @param size 
 * @return VOID* 
 */
VOID *ql_malloc(UINT64 size);

/**
 * @brief 
 * 
 * @param dest 
 * @param src 
 * @param n 
 * @return VOID* 
 */
VOID *ql_memmove(VOID *dest, const VOID *src, UINT64 n);

/**
 * @brief 
 * 
 * @param str1 
 * @param str2 
 * @param n 
 * @return INT32 
 */
INT32 ql_memcmp(const VOID *str1, const VOID *str2, UINT64 n);

#ifdef __cplusplus
}
#endif

#endif
