#include "qhal_errorCode.h"
#include "qhal_mutex.h"
#include "ql_os.h"
#include <stdio.h>
#include <stdlib.h>

oprt_ret Qhal_mutex_init(Qhal_mutex_t *handle)
{
    qint32_t ret;
    if (!handle)
    {
        return OPRT_INVALID_PARM;
    }

    ret =  ql_os_mutex_create((ql_mutex_t *)handle);
    if(ret != 0)
    {
        return OPRT_MUTEX_CREAT_FAILED;
    }
    return OPRT_OK;
}

oprt_ret Qhal_mutex_lock(Qhal_mutex_t handle)
{
    qint32_t ret;

    if (!handle)
    {
        return OPRT_INVALID_PARM;
    }

    ret = ql_os_mutex_lock((ql_mutex_t)handle);
    if(ret != 0)
    {
        return OPRT_MUTEX_LOCK_FAILED;
    }

    return OPRT_OK;
}

oprt_ret Qhal_mutex_unlock(Qhal_mutex_t handle)
{
    qint32_t ret;
    if (!handle)
    {
        return OPRT_INVALID_PARM;
    }

    ret = ql_os_mutex_unlock((ql_mutex_t)handle);
    if (ret != 0)
    {
        return OPRT_MUTEX_UNLOCK_FAILED;
    }

    return OPRT_OK;
}

oprt_ret Qhal_mutex_release(Qhal_mutex_t handle)
{
    qint32_t ret;
    if (!handle)
    {
        return OPRT_INVALID_PARM;
    }

    ret = ql_os_mutex_delete(handle);
    if (ret != 0)
    {
        return OPRT_MUTEX_RELEASE_FAILED;
    }

    return OPRT_OK;
}
