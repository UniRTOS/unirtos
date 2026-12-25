#include "qhal_errorCode.h"
#include "qhal_thread.h"
#include "qhal_memory.h"
#include "ql_os.h"
#include "qhal_log.h"
oprt_ret Qhal_thread_create(Qhal_thread_t *thread,
							char *name,
							quint32_t stack_size,
							Qhal_threadPrio_e priority,
							Qhal_threadFunc_f func,
							void *arg)
{
	quint8_t vpriority;
	qint32_t ret;
	if (!thread)
	{
		return OPRT_INVALID_PARM;
	}

	switch (priority)
	{
	case QHAL_THREAD_PRIO_HIGH:
		vpriority = 4;
		break;

	case QHAL_THREAD_PRIO_MIDHIGH:
		vpriority = 4;
		break;

	case QHAL_THREAD_PRIO_MID:
		vpriority = 3;
		break;

	case QHAL_THREAD_PRIO_MIDLOW:
		vpriority = 2;
		break;

	case QHAL_THREAD_PRIO_LOW:
		vpriority = 2;
		break;
	default:
		return OPRT_INVALID_PARM;
		break;
	}
	ret = ql_os_task_create((ql_task_t *)thread,(quint32_t)stack_size,vpriority,name,func,(void *const)arg);
	if (ret != QL_OS_OK)
	{
		Qhal_log_output("task_create failed:%d\n",ret);
		return OPRT_THRD_CREAT_FAILED;
	}
	return OPRT_OK;
}

oprt_ret Qhal_thread_release(Qhal_thread_t thread)
{
	if (thread == NULL)
	{
		ql_os_task_delete(NULL);
	}
	else
	{
		ql_os_task_delete((ql_task_t)thread);
	}
	return OPRT_OK;
}
