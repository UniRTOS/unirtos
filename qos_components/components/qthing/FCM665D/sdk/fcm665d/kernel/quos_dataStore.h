/*************************************************************************
** @author : larry.chen
** @version : 0.0.1
** @date : 2023.03.03
** @brief : the implements of dataStore
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QUOS_DATASTORE_H__
#define __QUOS_DATASTORE_H__

#include "quos_config.h"

#if (1 == CONFIG_KERNEL_ENABLE_DATASAFE)
#ifdef __cplusplus
extern "C"
{
#endif

typedef qbool (*Quos_dsWriteCb_f)(const char *filename, quint32_t offset, quint8_t *writeBuf, quint32_t writeLen);
typedef qbool (*Quos_dsReadCb_f)(const char *filename, quint32_t offset, quint8_t *readBuf, quint32_t readLen);

typedef struct
{
    char *filename;
    Quos_dsWriteCb_f writeCb;
    Quos_dsReadCb_f readCb;
} Quos_dsFileInfo_t;

typedef struct
{
    quint8_t id;
    qbool isString;
    void *dat;
    quint16_t maxLen;
} Quos_dsKeyValue_t;

/**
** @brief : write data to file
** @param [in] filename: file name
** @param [in] buf: data
** @param [in] bufLen: data len
** @param [in] aesKey: aes key
** @return : TRUE: write success, FALSE: write fail
** @note: write and read should use same aesKey
**/
qbool Quos_dsWrite(const void *buf, quint16_t bufLen, const quint8_t *aesKey, Quos_dsFileInfo_t *fileInfo);

/**
** @brief : read data from file
** @param [in] filename: file name
** @param [out] buf: data
** @param [in] aesKey: aes key
** @return : read data length
** @note: write and read should use same aesKey
**/
quint32_t Quos_dsRead(void **buf, const quint8_t *aesKey, Quos_dsFileInfo_t *fileInfo);

/**
** @brief : read data from file
** @param [in] filename: file name
** @param [out] keyValueNode: key-value data
** @param [in] aesKey: aes key
** @return : TRUE: read success, FALSE: read fail
** @note: write and read should use same aesKey
**/
qbool Quos_dsKvRead(const Quos_dsKeyValue_t keyValueNode[], const quint8_t *aesKey, Quos_dsFileInfo_t *fileInfo);

/**
** @brief : write key-value data to file
** @param [in] filename: file name
** @param [in] keyValueNode: key-value data
** @param [in] aesKey: aes key
** @return : TRUE: write success, FALSE: write fail
** @note: write and read should use same aesKey
**/
qbool Quos_dsKvWrite(const Quos_dsKeyValue_t keyValueNode[], const quint8_t *aesKey, Quos_dsFileInfo_t *fileInfo);

#ifdef __cplusplus
}
#endif

#endif /* CONFIG_KERNEL_ENABLE_DATASAFE */
#endif /* __QUOS_DATASTORE_H__ */
