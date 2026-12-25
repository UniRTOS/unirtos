/**
 * @file ql_timer.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2024-03-27
 * 
 * @copyright Copyright (c) 2024
 * 
 * 
 * 硬件定时器相关接口
 * 
 */

#ifndef QL_TIMER_H
#define QL_TIMER_H

#include "ql_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/// @brief 
typedef void (*ql_timer_callback_t)(void *);

typedef enum
{
    QL_TIMER_SUCCESS                        = 0,
    QL_TIMER_EXECUTE_ERR                    = -1,
    QL_TIMER_INVALID_PARAM_ERR              = -2,
    QL_TIMER_NOT_SUPPORT                    = -3,
    QL_TIMER_NOT_OPEN_ERR                   = -4,
}ql_timer_errcode_t;

/// @brief 定时器编号
typedef enum
{
    QL_TIMER_0 = 0,     /* FCM665D support timer0/1/2 but timer2 has been used for time cali, do not use it, it will cause chip reset */
    QL_TIMER_1,
    QL_TIMER_2,
    QL_TIMER_MAX
} ql_timer_number_t;

/// @brief 定时器配置结构体
typedef struct{
    qBOOL is_us;
    qBOOL is_oneshot;
    uint32_t base_clk;        /***< 需要根据硬件的HD说明进行设置，对应的定时器支持的clk */
    uint32_t count;           /***< 如果is_us为真，则表示计时单位为 us，否则为 ms*/
    ql_timer_callback_t cb;
    void* param;
}ql_timer_cfg_t;

/**
 * @brief 
 * 
 * @param timer_id 
 * @param cfg 
 * @return ql_ret_t 
 */
ql_ret_t ql_timer_init(ql_timer_number_t timer_id, ql_timer_cfg_t cfg);

/**
 * @brief 
 * 
 * @param timer_id 
 * @param cont 
 * @return ql_ret_t 
 */
ql_ret_t ql_timer_get_cnt(ql_timer_number_t timer_id, uint32_t *count);

/**
 * @brief 
 * 
 * @param timer_id 
 * @return ql_ret_t 
 */
ql_ret_t ql_timer_deinit(ql_timer_number_t timer_id);

/**
 * @brief 
 * 
 * @param timer_id 
 * @return ql_ret_t 
 */
ql_ret_t ql_timer_start(ql_timer_number_t timer_id);

/**
 * @brief 
 * 
 * @param timer_id 
 * @return ql_ret_t 
 */
ql_ret_t ql_timer_stop(ql_timer_number_t timer_id);

/**
 * @brief 
 * 
 * @param timer_id 
 * @param period 
 * @return ql_ret_t 
 */
ql_ret_t ql_timer_change_period(ql_timer_number_t timer_id, uint32_t period);

/**
 * @brief 
 * 
 * @param timer_id 
 * @param period 
 * @return ql_ret_t 
 */
ql_ret_t ql_timer_change_period_us(ql_timer_number_t timer_id, uint32_t period);

#ifdef __cplusplus
}
#endif

#endif
