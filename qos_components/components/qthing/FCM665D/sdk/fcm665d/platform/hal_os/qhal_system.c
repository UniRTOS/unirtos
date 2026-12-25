#include "qhal_errorCode.h"
#include "qhal_system.h"
#include "qhal_os_define.h"
#include <sys/time.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "ql_os.h"
#include <reset_reason.h>
#include "ql_wdg.h"
quint64_t Qhal_system_getTickCount(void)
{
#ifdef portUSING_MPU_WRAPPERS
    return 0;
#else
    return 0;
#endif
}

oprt_ret Qhal_system_init(void)
{
    ql_wdg_finalize();
    return OPRT_OK;
}
quint64_t Qhal_system_getMsMax(void)
{
    return 0xFFFFFFFF; 
}

quint64_t Qhal_system_getMs(void)
{
 	return  (quint64_t)ql_os_uptime_ms();
}

void Qhal_system_sleepUs(quint32_t us)
{
    UNUSED(us);
}

void Qhal_system_sleepMs(quint32_t ms)
{
    ql_os_task_sleep_ms(ms);
	return ;
}

void Qhal_system_reset(void)
{
    Qhal_log_output("<<<<<<<<<<<<<<<<<<reboot>>>>>>>>>>>>>>>>>\n");
    bk_reboot();
}

Qhal_resetReason_e Qhal_system_getResetReason()
{
 quint32_t value = bk_misc_get_reset_reason();
    Qhal_resetReason_e bk_value;

    switch (value)
    {
    case RESET_SOURCE_POWERON:
        bk_value = QHAL_RESET_REASON_POWERON;
        break;

    case RESET_SOURCE_REBOOT:
        bk_value = QHAL_RESET_REASON_SOFTWARE;
        break;

    case RESET_SOURCE_WATCHDOG:
        bk_value = QHAL_RESET_REASON_HW_WDOG;
        break;

    case RESET_SOURCE_DEEPPS_GPIO:
    case RESET_SOURCE_DEEPPS_RTC:
        bk_value = QHAL_RESET_REASON_DEEPSLEEP;
        break;
    case RESET_SOURCE_CRASH_UNDEFINED:
    case RESET_SOURCE_CRASH_PREFETCH_ABORT:
    case RESET_SOURCE_CRASH_DATA_ABORT:
    case RESET_SOURCE_CRASH_UNUSED:
        bk_value = QHAL_RESET_REASON_FAULT;
        break;

    default:
        bk_value = QHAL_RESET_REASON_UNKNOWN;
        break;
    }

    return bk_value;
}

quint32_t Qhal_system_getRandom(void)
{
	return (qint32_t)rand();
}

char *Qhal_system_getDevType(void)
{
    return (char *)OC;
}

char *Qhal_system_getFwVersion(void)
{
    return (char *)ATI;
}

char *Qhal_system_getTestVersion(void)
{
    return (char *)V;
}