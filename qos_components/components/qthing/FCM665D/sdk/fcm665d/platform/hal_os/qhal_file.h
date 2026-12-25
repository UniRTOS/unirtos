/**
 * @file qhal_file.h
 * @version 0.0.1
 * @date 2023.03.02
 * @brief the implements of os file
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_FILE_H__
#define __QHAL_FILE_H__

#include "qhal_types.h"
#include "qhal_os_define.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief File open flags
     */
    typedef enum
    {
        QHAL_O_RDONLY = 1,     /**< Open a file as read only */
        QHAL_O_WRONLY = 2,     /**< Open a file as write only */
        QHAL_O_RDWR = 3,       /**< Open a file as read and write */
        QHAL_O_CREAT = 0x0100, /**< Create a file if it does not exist */
        QHAL_O_TRUNC = 0x0400  /**< Truncate the existing file to zero size */
    } Qhal_openFlags_e;

    /**
     * @brief File seek whence (reference position)
     */
    typedef enum
    {
        QHAL_SEEK_SET = 0, /**< Seek relative to an absolute position (beginning of file) */
        QHAL_SEEK_CUR,     /**< Seek relative to the current file position */
        QHAL_SEEK_END      /**< Seek relative to the end of the file */
    } Qhal_seekWhence_e;

    /**
     * @brief File access modes
     */
    typedef enum
    {
        QHAL_ACCESS_F_OK = 0x00, /**< Check for file existence */
        QHAL_ACCESS_X_OK = 0x01, /**< Check for execute permission */
        QHAL_ACCESS_W_OK = 0x02, /**< Check for write permission */
        QHAL_ACCESS_R_OK = 0x04  /**< Check for read permission */
    } Qhal_accessMode_e;

    /**
     * @brief Initialize the file system
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API must be called before using any other file system functions
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_file_init(void);

    /**
     * @brief Open file
     * @param[in] path Path of file to open
     * @param[in] flags File open flags (see Qhal_openFlags_e)
     * @return File handle on success, NULL on failure
     * @note This API is used to open a file with specified flags
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    Qhal_file_t Qhal_file_open(const char *path, qint32_t flags);

    /**
     * @brief Close file
     * @param[in] file File handle to close
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used to close a file and release associated resources
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_file_close(Qhal_file_t file);

    /**
     * @brief Read file
     * @param[in] file File handle
     * @param[out] buf Buffer to store read data
     * @param[in] len Number of bytes to read
     * @return Number of bytes read on success, negative value on error
     * @note This API is used to read data from a file into a buffer
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_file_read(Qhal_file_t file, void *buf, quint32_t len);

    /**
     * @brief Write file
     * @param[in] file File handle
     * @param[in] buf Buffer containing data to write
     * @param[in] len Number of bytes to write
     * @return Number of bytes written on success, negative value on error
     * @note This API is used to write data from a buffer to a file
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_file_write(Qhal_file_t file, void *buf, quint32_t len);

    /**
     * @brief Remove file
     * @param[in] path Path of file to remove
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used to delete a file from the file system
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_file_remove(const char *path);

    /**
     * @brief Seek to the offset position of the file
     * @param[in] file File handle
     * @param[in] offs Offset in bytes
     * @param[in] whence Reference position for seek (see Qhal_seekWhence_e)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used to move the file pointer to a specific position
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_file_seek(Qhal_file_t file, qint64_t offs, qint32_t whence);

    /**
     * @brief Get current position of file
     * @param[in] file File handle
     * @return Current file position (offset in bytes) on success, negative value on error
     * @note This API is used to get the current position of the file pointer
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_file_tell(Qhal_file_t file);

    /**
     * @brief Get file size
     * @param[in] path Path of file
     * @return File size in bytes on success, negative value on error
     * @note This API is used to get the size of a file
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_file_getSize(const char *path);

    /**
     * @brief Judge if the file can be accessed
     * @param[in] path Path of file to check
     * @param[in] mode Access mode to check (see Qhal_accessMode_e)
     * @return OPRT_OK on success (access permitted), otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used to check if a file exists and/or can be accessed with specified permissions
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_file_access(const char *path, qint32_t mode);

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_FILE_H__ */