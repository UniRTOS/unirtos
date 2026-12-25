/**
 * @file ql_debug.h
 * @author ZhangYuanyuan (yuan.zhang@quectel.com)
 * @brief 
 * @version 0.1
 * @date 2024-04-24
 * 
 * Copyright (c) 2024, Quectel Wireless Solutions Co., Ltd. All rights reserved. Quectel Wireless Solutions Proprietary and Confidential.
 * 
 */
#ifndef __QL_DEBUG_H__
#define __QL_DEBUG_H__

#include "ql_type.h"
#include <os/os.h>
#include <components/system.h>
#if CONFIG_STDIO_PRINTF
#include <stdio.h>
#endif

#define _QL_LOG_PRINTF    bk_printf_ext
#define _QL_RAW_PRINTF    bk_printf_raw


#define QL_DEBUG_LEVEL_NONE     0
#define QL_DEBUG_LEVEL_ERROR    1
#define QL_DEBUG_LEVEL_WARN     2
#define QL_DEBUG_LEVEL_INFO     3
#define QL_DEBUG_LEVEL_DEBUG    4
#define QL_DEBUG_LEVEL_VERBOSE  5


#ifndef QL_DEBUG_LEVEL
#define QL_DEBUG_LEVEL       QL_DEBUG_LEVEL_INFO
#endif
#define QL_LOG_LEVEL         QL_DEBUG_LEVEL

#define ql_printf(...)          \
    do{                         \
        printf(__VA_ARGS__);    \
    }while(0)


#define ql_log(...)                                 \
    do{                                             \
        printf("\r\n");                             \
        printf(__VA_ARGS__);                        \
        printf("\r\n");                             \
    }while(0)

#define ql_debug(level, ...)                                        \
    do{                                                             \
        if(QL_DEBUG_LEVEL >= level){                                \
            printf("\r\n");                                         \
            if (QL_DEBUG_LEVEL_ERROR == level)                      \
            {                                                       \
                printf("[ERROR] [%s:%d]", __FUNCTION__, __LINE__);  \
            }                                                       \
            printf(__VA_ARGS__);                                    \
            printf("\r\n");                                         \
        }                                                           \
    }while(0)


#define ql_debug_with_tag(tag, level, ...)                              \
    do{                                                                 \
        if(QL_DEBUG_LEVEL >= level){                                    \
            printf("[%s] ", tag);                                       \
            if (QL_DEBUG_LEVEL_ERROR == level)                          \
            {                                                           \
                printf("error: func:%s, line: %d", __FILE__, __LINE__); \
            }                                                           \
            printf("[%s]", tag);                                        \
        }                                                               \
    }while(0)


#if (QL_LOG_LEVEL >= QL_DEBUG_LEVEL_ERROR)
#define QL_LOGE( tag, format, ... )         do{int level; level = shell_get_log_level(); shell_set_log_level(QL_LOG_LEVEL); _QL_LOG_PRINTF(QL_DEBUG_LEVEL_ERROR, tag, format,  ##__VA_ARGS__); shell_set_log_level(level);}while(0)
#define QL_RAW_LOGE( tag, format, ... )     do{int level; level = shell_get_log_level(); shell_set_log_level(QL_LOG_LEVEL); _QL_RAW_PRINTF(QL_DEBUG_LEVEL_ERROR, tag, format,  ##__VA_ARGS__); shell_set_log_level(level);}while(0)
#else
#define QL_LOGE(tag, format, ...)           (void)(format, ##__VA_ARGS__)
#define QL_RAW_LOGE(tag, format, ...)       (void)(format, ##__VA_ARGS__)
#endif

#if (QL_LOG_LEVEL >= QL_DEBUG_LEVEL_WARN)
#define QL_LOGW( tag, format, ... )         do{int level; level = shell_get_log_level(); shell_set_log_level(QL_LOG_LEVEL); _QL_LOG_PRINTF(QL_DEBUG_LEVEL_WARN, tag, format,  ##__VA_ARGS__); shell_set_log_level(level);}while(0)
#define QL_RAW_LOGW( tag, format, ... )     do{int level; level = shell_get_log_level(); shell_set_log_level(QL_LOG_LEVEL); _QL_RAW_PRINTF(QL_DEBUG_LEVEL_WARN, tag, format,  ##__VA_ARGS__); shell_set_log_level(level);}while(0)
#else
#define QL_LOGW(tag, format, ...)           (void)(format, ##__VA_ARGS__)
#define QL_RAW_LOGW(tag, format, ...)       (void)(format, ##__VA_ARGS__)
#endif

#if (QL_LOG_LEVEL >= QL_DEBUG_LEVEL_INFO)
#define QL_LOGI( tag, format, ... )         do{int level; level = shell_get_log_level(); shell_set_log_level(QL_LOG_LEVEL); _QL_LOG_PRINTF(QL_DEBUG_LEVEL_INFO, tag, format,  ##__VA_ARGS__); shell_set_log_level(level);}while(0)
#define QL_RAW_LOGI( tag, format, ... )     do{int level; level = shell_get_log_level(); shell_set_log_level(QL_LOG_LEVEL); _QL_RAW_PRINTF(QL_DEBUG_LEVEL_INFO, tag, format,  ##__VA_ARGS__); shell_set_log_level(level);}while(0)
#else
#define QL_LOGI(tag, format, ...)           (void)(format, ##__VA_ARGS__)
#define QL_RAW_LOGI(tag, format, ...)       (void)(format, ##__VA_ARGS__)
#endif

#if (QL_LOG_LEVEL >= QL_DEBUG_LEVEL_DEBUG)
#define QL_LOGD( tag, format, ... )         do{int level; level = shell_get_log_level(); shell_set_log_level(QL_LOG_LEVEL); _QL_LOG_PRINTF(QL_DEBUG_LEVEL_DEBUG, tag, format,  ##__VA_ARGS__); shell_set_log_level(level);}while(0)
#define QL_RAW_LOGD( tag, format, ... )     do{int level; level = shell_get_log_level(); shell_set_log_level(QL_LOG_LEVEL); _QL_RAW_PRINTF(QL_DEBUG_LEVEL_DEBUG, tag, format,  ##__VA_ARGS__); shell_set_log_level(level);}while(0)
#else
#define QL_LOGD(tag, format, ...)           (void)(format, ##__VA_ARGS__)
#define QL_RAW_LOGD(tag, format, ...)       (void)(format, ##__VA_ARGS__)
#endif

#if (QL_LOG_LEVEL >= QL_DEBUG_LEVEL_VERBOSE)
#define QL_LOGV( tag, format, ... )         do{int level; level = shell_get_log_level(); shell_set_log_level(QL_LOG_LEVEL); _QL_LOG_PRINTF(QL_DEBUG_LEVEL_VERBOSE, tag, format,  ##__VA_ARGS__); shell_set_log_level(level);}while(0)
#define QL_RAW_LOGV( tag, format, ... )     do{int level; level = shell_get_log_level(); shell_set_log_level(QL_LOG_LEVEL); _QL_RAW_PRINTF(QL_DEBUG_LEVEL_VERBOSE, tag, format,  ##__VA_ARGS__); shell_set_log_level(level);}while(0)
#else
#define QL_LOGV(tag, format, ...)           (void)(format, ##__VA_ARGS__)
#define QL_RAW_LOGV(tag, format, ...)       (void)(format, ##__VA_ARGS__)
#endif

#define QL_LOG_RAW(format, ...)             _QL_RAW_PRINTF(QL_DEBUG_LEVEL_NONE, NULL, format, ##__VA_ARGS__)

#endif // __QL_DEBUG_H__
