/**
 * @file qhal_flash.h
 * @version 0.0.1
 * @date 2023.03.08
 * @brief Flash HAL driver interface
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_FLASH_H__
#define __QHAL_FLASH_H__

#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Flash partition types
     */
    typedef enum
    {
        QHAL_FLASH_PARTITION_TYPE_BOOTLOADER = 0,    /**< Bootloader partition */
        QHAL_FLASH_PARTITION_TYPE_APP,               /**< Application partition */
        QHAL_FLASH_PARTITION_TYPE_FOTA,              /**< FOTA (Firmware Over The Air) partition */
        QHAL_FLASH_PARTITION_TYPE_SOTA,              /**< SOTA (Software Over The Air) partition */
        QHAL_FLASH_PARTITION_TYPE_QTHSDK_CONFIG,     /**< QTHSDK configuration partition */
        QHAL_FLASH_PARTITION_TYPE_QTHSDK_CONFIG_BAK, /**< QTHSDK configuration backup partition */
        QHAL_FLASH_PARTITION_TYPE_TIME_STAMP,        /**< Time stamp partition */
        QHAL_FLASH_PARTITION_TYPE_TIME_STAMP_BAK,    /**< Time stamp backup partition */
        QHAL_FLASH_PARTITION_TYPE_FREE,              /**< Free/unused partition */
        QHAL_FLASH_PARTITION_TYPE_MAX                /**< Maximum partition type indicator (invalid type) */
    } Qhal_flash_paritionType_e;

    /**
     * @brief Flash partition information structure
     */
    typedef struct
    {
        quint32_t block_size;    /**< Size of each block in bytes */
        quint32_t start_addr;    /**< Start address of the partition */
        quint32_t size;          /**< Total size of the partition in bytes */
        quint32_t facePartition; /**< Face partition identifier */
    } Qhal_flash_partitionInfo_t;

    /**
     * @brief Read data from flash memory
     * @param[in] addr Flash memory address to read from
     * @param[out] dst Pointer to the buffer where data will be stored
     * @param[in] size Number of bytes to read
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function reads data from the specified flash address into the provided buffer
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_flash_read(quint32_t addr, quint8_t *dst, quint32_t size);

    /**
     * @brief Write data to flash memory
     * @param[in] addr Flash memory address to write to
     * @param[in] src Pointer to the buffer containing data to be written
     * @param[in] size Number of bytes to write
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function writes data from the provided buffer to the specified flash address.
     *       The flash must be erased before writing to it.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_flash_write(quint32_t addr, quint8_t *src, quint32_t size);

    /**
     * @brief Erase flash memory
     * @param[in] addr Flash memory address to start erasing from
     * @param[in] size Number of bytes to erase
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function erases the specified region of flash memory. Erasing sets all bits to 1.
     *       Flash memory must be erased before writing to it.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_flash_erase(quint32_t addr, quint32_t size);

    /**
     * @brief Get flash partition information
     * @param[in] type Flash partition type (see Qhal_flash_paritionType_e)
     * @param[out] info Pointer to the structure that will receive partition information
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function retrieves information about the specified flash partition
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_flash_getPartitionInfo(Qhal_flash_paritionType_e type, Qhal_flash_partitionInfo_t *info);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __QHAL_FLASH_H__ */