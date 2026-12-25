/*************************************************************************
** @version : 0.0.1
** @date : 2023.03.02
** @brief : the implements of OS dependent definitions
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/
#ifndef __QHAL_OS_DEFINE_H__
#define __QHAL_OS_DEFINE_H__
#include "qhal_types.h"
#include <components/log.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C"
{
#endif


/*******************************************************************************
                                qhal_file
*******************************************************************************/
typedef void* Qhal_file_t;
#define QHAL_FILE_INVALID NULL

/*******************************************************************************
                                qhal_mutex
*******************************************************************************/
typedef void *Qhal_mutex_t;

/*******************************************************************************
                                qhal_semaphore
*******************************************************************************/
typedef void *Qhal_sem_t;

/*******************************************************************************
                                qhal_socket
*******************************************************************************/
#define QHAL_FDS_BITS_TYPE long int
typedef qint32_t Qhal_socket_t;
typedef struct
{
    QHAL_FDS_BITS_TYPE __fds_bits[(64+7)/8];
} Qhal_fdSet_t;
#define QHAL_SOCKET_INVALID -1

/*******************************************************************************
                                qhal_thread
*******************************************************************************/
typedef void *Qhal_thread_t;
typedef void Qhal_threadRet_t;
typedef Qhal_threadRet_t (*Qhal_threadFunc_f)(void *);
#define QHAL_THREAD_END Qhal_thread_release(NULL)

// extern void bk_printf(const char *fmt, ...);
#define Qhal_log_output(format, ...) BK_LOGI("QHAL", format, ##__VA_ARGS__)
#ifdef __cplusplus
}
#endif

#endif /*__QHAL_OS_DEFINE_H__ */
