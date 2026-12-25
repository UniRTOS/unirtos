/**
 * @file ql_wdg.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2024-03-27
 * 
 * @copyright Copyright (c) 2024
 * 
 */


#ifndef QL_WDG_H
#define QL_WDG_H

#include "ql_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    QL_WDG_SUCCESS      = 0,
    QL_WDG_EXECUTE_ERR,
    QL_WDG_INVALID_PARAM_ERR,
}ql_wdg_errcode_e;

/**
 * @brief 
 * 
 * @param timeout 
 * @return ql_ret_t 
 */
ql_ret_t ql_wdg_init(uint32_t timeout);

/**
 * @brief 
 * 
 * @param timeout 
 * @return ql_ret_t 
 */
ql_ret_t ql_wdg_deinit(void);

/**
 * @brief 
 * 
 * @return ql_ret_t 
 */
ql_ret_t ql_wdg_reload(void);

/**
 * @brief 
 * 
 * @return ql_ret_t 
 */
ql_ret_t ql_wdg_finalize(void);

/**
 * @brief 启动看门狗
 * 
 * @return ql_ret_t 
 */
ql_ret_t ql_wdg_start(void);

/**
 * @brief 停止看门狗
 * 
 * @return ql_ret_t 
 */
ql_ret_t ql_wdg_stop(void);

#ifdef __cplusplus
}
#endif

#endif
