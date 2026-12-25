#include "qhal_errorCode.h"
#include "qhal_memory.h"
#include <stdlib.h>
#include <string.h>
#include <ql_mem.h>
#include "mem.h"
#include <common/bk_typedef.h>
#include <os/mem.h>
#include <os/str.h>
#include <os/os.h>
// #include "tls_rtos.h"
#include <stddef.h>
#include "mmgmt.h"
// #include "rtos_impl.h"
#include <components/system.h>
#include "FreeRTOSConfig.h"
#include "FreeRTOS.h"

void *Qhal_mem_realloc(void *ptr, quint32_t size)
{
    return ql_realloc(ptr,size);
}

void *Qhal_mem_malloc(quint32_t size)
{
    return ql_malloc(size);
}

void Qhal_mem_free(void *ptr)
{
    ql_free(ptr);
}


quint32_t Qhal_mem_getFreeHeapSize(void)
{
    return xPortGetFreeHeapSize();
}
