#include "ql_timer.h"
#include "ql_assert.h"
#include <driver/timer.h>

#define QL_TIMER_LOG            os_printf

static ql_timer_cfg_t g_timer_objs[QL_TIMER_MAX] = { 0 };

static void _timer_isr(timer_id_t timer_id) {
    if (g_timer_objs[timer_id].cb) {
        g_timer_objs[timer_id].cb(g_timer_objs[timer_id].param);
    }
    if (g_timer_objs[timer_id].is_oneshot) {
        bk_timer_stop(timer_id);
    }
}

/**
 * @brief
 *
 * @param timer_id
 * @param cfg
 * @return ql_ret_t
 */
ql_ret_t ql_timer_init(ql_timer_number_t timer_id, ql_timer_cfg_t cfg) {
    QL_RETURN_IF_CONDITION_SATISFIED(timer_id >= QL_TIMER_MAX, QL_TIMER_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(0 == cfg.count, QL_TIMER_INVALID_PARAM_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_timer_driver_init(), BK_OK, QL_TIMER_EXECUTE_ERR);
    memcpy(&g_timer_objs[timer_id], &cfg, sizeof(ql_timer_cfg_t));
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_timer_enable(timer_id), BK_OK, QL_TIMER_EXECUTE_ERR);
    return QL_TIMER_SUCCESS;
}

/**
 * @brief
 *
 * @param timer_id
 * @param cont
 * @return ql_ret_t
 */
ql_ret_t ql_timer_get_cnt(ql_timer_number_t timer_id, uint32_t* count) {
    QL_RETURN_IF_CONDITION_SATISFIED(timer_id >= QL_TIMER_MAX, QL_TIMER_INVALID_PARAM_ERR);
    QL_RETURN_IF_NULL(count, QL_TIMER_EXECUTE_ERR);
    *count = bk_timer_get_cnt(timer_id);
    return QL_TIMER_SUCCESS;
}

/**
 * @brief
 *
 * @param timer_id
 * @return ql_ret_t
 */
ql_ret_t ql_timer_deinit(ql_timer_number_t timer_id) {
    QL_RETURN_IF_CONDITION_SATISFIED(timer_id >= QL_TIMER_MAX, QL_TIMER_INVALID_PARAM_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_timer_stop(timer_id), BK_OK, QL_TIMER_EXECUTE_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_timer_disable(timer_id), BK_OK, QL_TIMER_EXECUTE_ERR);
    memset(&g_timer_objs[timer_id], 0x0, sizeof(ql_timer_cfg_t));
    return QL_TIMER_SUCCESS;
}

/**
 * @brief
 *
 * @param timer_id
 * @return ql_ret_t
 */
ql_ret_t ql_timer_start(ql_timer_number_t timer_id) {
    QL_RETURN_IF_CONDITION_SATISFIED(timer_id >= QL_TIMER_MAX, QL_TIMER_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(0 == g_timer_objs[timer_id].count, QL_TIMER_INVALID_PARAM_ERR);
    uint32_t time_us = g_timer_objs[timer_id].is_us ? g_timer_objs[timer_id].count : g_timer_objs[timer_id].count * 1000;
    if (g_timer_objs[timer_id].is_us) {
        QL_RETURN_IF_FUNC_EXEC_ERR(bk_timer_delay_with_callback(timer_id, time_us, _timer_isr), BK_OK, QL_TIMER_EXECUTE_ERR);
    } else {
        QL_RETURN_IF_FUNC_EXEC_ERR(bk_timer_start(timer_id, time_us / 1000, _timer_isr), BK_OK, QL_TIMER_EXECUTE_ERR);
    }
    return QL_TIMER_SUCCESS;
}

/**
 * @brief
 *
 * @param timer_id
 * @return ql_ret_t
 */
ql_ret_t ql_timer_stop(ql_timer_number_t timer_id) {
    QL_RETURN_IF_CONDITION_SATISFIED(timer_id >= QL_TIMER_MAX, QL_TIMER_INVALID_PARAM_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_timer_stop(timer_id), BK_OK, QL_TIMER_EXECUTE_ERR);
    return QL_TIMER_SUCCESS;
}

/**
 * @brief
 *
 * @param timer_id
 * @param period
 * @return ql_ret_t
 */
ql_ret_t ql_timer_change_period(ql_timer_number_t timer_id, uint32_t period) {
    QL_RETURN_IF_CONDITION_SATISFIED(timer_id >= QL_TIMER_MAX, QL_TIMER_INVALID_PARAM_ERR);
    g_timer_objs[timer_id].is_us = 0;
    g_timer_objs[timer_id].count = period;
    return QL_TIMER_SUCCESS;
}

/**
 * @brief
 *
 * @param timer_id
 * @param period
 * @return ql_ret_t
 */
ql_ret_t ql_timer_change_period_us(ql_timer_number_t timer_id, uint32_t period) {
    QL_RETURN_IF_CONDITION_SATISFIED(timer_id >= QL_TIMER_MAX, QL_TIMER_INVALID_PARAM_ERR);
    g_timer_objs[timer_id].is_us = 1;
    g_timer_objs[timer_id].count = period;
    return QL_TIMER_SUCCESS;
}
