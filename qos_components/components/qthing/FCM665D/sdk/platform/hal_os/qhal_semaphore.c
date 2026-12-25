#include "qhal_errorCode.h"
#include "qhal_semaphore.h"
#include "ql_os.h"
#include <stdlib.h>



typedef struct
{
    void *sem;
} QHAL_SEM_MANAGE, *P_QHAL_SEM_MANAGE;

oprt_ret Qhal_semaphore_init(Qhal_sem_t *handle, const quint32_t sem_cnt, const quint32_t sem_max)
{
    UNUSED(sem_cnt);
    if (!handle)
    {
        return OPRT_INVALID_PARM;
    }
    if (QL_OS_OK != ql_os_semaphore_create((ql_sem_t *)handle, sem_max,0))
    {
        return OPRT_SEM_CREAT_FAILED;
    }

    return OPRT_OK;

}

oprt_ret Qhal_semaphore_wait(Qhal_sem_t handle, quint32_t timeout)
{
     if (!handle)
    {
        return OPRT_INVALID_PARM;
    }

    int ret;
    if (timeout == QHAL_SEM_WAIT_FOREVER)
    {
        ret = ql_os_semaphore_wait((ql_sem_t)handle, QL_WAIT_FOREVER);
    }
    else
    {
        quint32_t ticks = timeout;

        if (ticks == 0)
        {
            ticks = 1;
        }
        ret = ql_os_semaphore_wait((ql_sem_t)handle, ticks);
    }
    if (QL_OS_OK != ret)
    {
        return OPRT_SEM_WAIT_FAILED;
    }

    return OPRT_OK;

}

oprt_ret Qhal_semaphore_post(Qhal_sem_t handle)
{
    if (!handle)
    {
        return OPRT_INVALID_PARM;
    }
    int ret;
    ret = ql_os_semaphore_release((ql_sem_t)handle);
    if (QL_OS_OK != ret)
    {
        return OPRT_SEM_POST_FAILED;
    }

    return OPRT_OK;

}

oprt_ret Qhal_semaphore_release(Qhal_sem_t handle)
{
    if (!handle)
    {
        return OPRT_INVALID_PARM;
    }

    ql_os_semaphore_delete((ql_sem_t)handle);

    return OPRT_OK;

}
