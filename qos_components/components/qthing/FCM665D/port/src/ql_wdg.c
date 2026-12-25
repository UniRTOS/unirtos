#include "ql_wdg.h"
#include "ql_assert.h"
#include <driver/wdt.h>
#include <bk_wdt.h>


static uint32_t g_wdg_timeout = 0;

/**
 * @brief
 *
 * @param timeout
 * @return ql_ret_t
 */
ql_ret_t ql_wdg_init(uint32_t timeout) {
    g_wdg_timeout = 0;
    QL_RETURN_IF_CONDITION_SATISFIED(timeout == 0, QL_RET_ERR);
    bk_wdt_stop();
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wdt_driver_init(), BK_OK, QL_RET_ERR);
    g_wdg_timeout = timeout;
    return QL_RET_OK;
}

/**
 * @brief
 *
 * @param timeout
 * @return ql_ret_t
 */
ql_ret_t ql_wdg_deinit(void) {
    bk_wdt_stop();
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wdt_driver_deinit(), BK_OK, QL_RET_ERR);
    g_wdg_timeout = 0;
    return QL_RET_OK;
}

/**
 * @brief
 *
 * @return ql_ret_t
 */
ql_ret_t ql_wdg_reload(void) {
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wdt_feed(), BK_OK, QL_RET_ERR);
    return QL_RET_OK;
}

/**
 * @brief
 *
 * @return ql_ret_t
 */
ql_ret_t ql_wdg_finalize(void) {
    return ql_wdg_stop();
}

/**
 * @brief 启动看门狗
 *
 * @return ql_ret_t
 */
ql_ret_t ql_wdg_start(void) {
    QL_RETURN_IF_CONDITION_SATISFIED(g_wdg_timeout == 0, QL_RET_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wdt_start(g_wdg_timeout), BK_OK, QL_RET_ERR);
    return QL_RET_OK;
}

/**
 * @brief 停止看门狗
 *
 * @return ql_ret_t
 */
ql_ret_t ql_wdg_stop(void) {
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_wdt_stop(), BK_OK, QL_RET_ERR);
    return QL_RET_OK;
}
