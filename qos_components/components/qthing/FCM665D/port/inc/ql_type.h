/**
 * @file ql_type.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2024-03-26
 * 
 * @copyright Copyright (c) 2024
 * 
 */
#ifndef __QL_TYPE_H
#define __QL_TYPE_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <common/bk_typedef.h>

#define VOID            void    ///定义PVOID类型
#define PVOID           void*   ///定义VOID类型

#define qBOOL           bool    ///定义qBOOL类型
#define qTRUE           true    /**< 定义qTRUE宏,表示真值*/
#define qFALSE          false   /**< 定义qFALSE宏,表示非真值*/

// typedef uint8_t         UINT8;  ///定义UINT8数据类型
// typedef uint16_t        UINT16; ///定义UINT16数据类型
// typedef uint32_t        UINT32; ///定义UINT32数据类型
// typedef uint64_t        UINT64; ///定义UINT64数据类型

// typedef int8_t          INT8;   ///定义INT8数据类型
// typedef int16_t         INT16;  ///定义INT16数据类型
// typedef int32_t         INT32;  ///定义INT32数据类型
// typedef int64_t         INT64;  ///定义INT64数据类型

typedef INT16           QL_RET;   ///定义函数接口返回数据类型
/// quectel 函数返回类型 一般用于函数接口返回数据类型
typedef int32_t         ql_ret_t;

typedef char            CHAR;    ///定义CHAR数据类型，字符
typedef unsigned char   UCHAR;   ///定义UCHAR数据类型，无符号字符
typedef unsigned char   uchar;
/// 定义浮点型数据
typedef float           FLOAT;      /**< 大小为4字节*/
typedef double          FLOAT64;    /**< 双浮点数据类型，大小为8字节*/

#define QL_OK           0
#define QL_FAIL         -1
#define QL_RET_OK       0         /**< 函数执行成功 */
#define QL_RET_ERR      -1        /**< 函数执行失败 */
#define QL_RET_NOT_SUPPORT  -2    /**< 不支持该函数 */

#endif
