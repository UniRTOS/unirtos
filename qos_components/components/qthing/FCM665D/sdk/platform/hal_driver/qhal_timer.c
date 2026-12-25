#include "qhal_timer.h"
#include "qhal_errorCode.h"
#include "qhal_memory.h"
#include "qhal_log.h"
#include "ql_timer.h"
typedef struct 
{
    Qhal_timerCfg_t cfg;
    qbool isInit;
    qbool isFaceInit;
}qhal_timerChange;

static qhal_timerChange g_timerCenter[QHAL_TIMER_NUM_MAX] = {0};

oprt_ret Qhal_timer_init(Qhal_timerNum_e timer_id, Qhal_timerCfg_t *cfg)
{
	if((timer_id > QHAL_TIMER_NUM_MAX)||(cfg == NULL))
	{
		Qhal_log_output("[%s] invalid param\n", __func__);
		return OPRT_INVALID_PARM;
	}
    if(g_timerCenter[timer_id].isInit)
    {
        return OPRT_COM_ERROR;
    }
    memcpy(&(g_timerCenter[timer_id].cfg),cfg,sizeof(Qhal_timerCfg_t));
    g_timerCenter[timer_id].isInit = TRUE;
	return OPRT_OK;
}


oprt_ret Qhal_timer_start(Qhal_timerNum_e timer_id, quint32_t us)
{

	if((timer_id > QHAL_TIMER_NUM_MAX)||(us == 0))
	{
		Qhal_log_output("[%s] invalid param\n", __func__);
		return OPRT_INVALID_PARM;
	}
    if(FALSE == g_timerCenter[timer_id].isInit)
    {
        return OPRT_COM_ERROR;
    }
	ql_timer_cfg_t cfg = { 
		.is_us = 1, 
		.count = us, 
		.is_oneshot = 0, 
		.cb = g_timerCenter[timer_id].cfg.cb, 
	};
	if(QL_TIMER_SUCCESS != ql_timer_init(timer_id, cfg))
	{
		Qhal_log_output("[%s] invalid param\n", __func__);
		return OPRT_COM_ERROR;
	}
	ql_timer_start(timer_id);

	return OPRT_OK;
}

oprt_ret Qhal_timer_stop(Qhal_timerNum_e timer_id)
{
	if(timer_id > QHAL_TIMER_NUM_MAX)
	{
		Qhal_log_output("[%s] invalid param\n", __func__);
		return OPRT_INVALID_PARM;
	}

	if(FALSE == g_timerCenter[timer_id].isInit)
    {
        return OPRT_COM_ERROR;
    }

	if(QL_TIMER_SUCCESS != ql_timer_stop(timer_id))
	{
		return OPRT_COM_ERROR;
	}
	return OPRT_OK;
}

oprt_ret Qhal_timer_deinit(Qhal_timerNum_e timer_id)
{
	if(timer_id > QHAL_TIMER_NUM_MAX)
	{
		Qhal_log_output("[%s] invalid param\n", __func__);
		return OPRT_INVALID_PARM;
	}

	if(FALSE == g_timerCenter[timer_id].isInit)
    {
        return OPRT_COM_ERROR;
    }

	if(QL_TIMER_SUCCESS != ql_timer_deinit(timer_id))
	{
		return OPRT_COM_ERROR;
	}
	return OPRT_OK;
}

oprt_ret Qhal_timer_get(Qhal_timerNum_e timer_id, quint32_t *us)
{
	if(timer_id > QHAL_TIMER_NUM_MAX)
	{
		Qhal_log_output("[%s] invalid param\n", __func__);
		return OPRT_INVALID_PARM;
	}

	if(FALSE == g_timerCenter[timer_id].isInit)
    {
        return OPRT_COM_ERROR;
    }

	if(QL_TIMER_SUCCESS != ql_timer_get_cnt(timer_id, (uint32_t *)us))
	{
		return OPRT_COM_ERROR;
	}

	return OPRT_OK;
}

oprt_ret  Qhal_timer_setTimeout(Qhal_timerNum_e timer_id, quint32_t us)
{
	if(timer_id > QHAL_TIMER_NUM_MAX)
	{
		Qhal_log_output("[%s] invalid param\n", __func__);
		return OPRT_INVALID_PARM;
	}

	if(FALSE == g_timerCenter[timer_id].isInit)
    {
        return OPRT_COM_ERROR;
    }

	if(QL_TIMER_SUCCESS !=  ql_timer_change_period_us(timer_id, us))
	{
		return OPRT_COM_ERROR;
	}
	return OPRT_OK;
}