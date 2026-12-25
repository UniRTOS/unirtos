#include "qhal_watchdog.h"
#include "qhal_errorCode.h"
#include "ql_wdg.h"
#include "qhal_log.h"

oprt_ret Qhal_watchdog_init(Qhal_wdogCfg_t *cfg)
{
    ql_ret_t ret = ql_wdg_init(cfg->interval_ms); 
    ret = ql_wdg_start();
    if(ret != QL_WDG_SUCCESS )
    {
        Qhal_log_output("Qhal_watchdog_init failed, ret = %d\n", ret);
        return OPRT_WDG_INIT_FAILED;
    }
    return OPRT_OK;
}

oprt_ret Qhal_watchdog_deinit(void)
{
    ql_wdg_finalize();
    return OPRT_OK;
}

oprt_ret Qhal_watchdog_refresh(void)
{
    ql_wdg_reload();
    return OPRT_OK;
}
