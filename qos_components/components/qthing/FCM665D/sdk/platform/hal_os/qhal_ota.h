/**
 * @file qhal_ota.h
 * @brief The implementation of OS OTA operations
 * @version 0.0.1
 * @date 2023.03.02
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_OTA_H__
#define __QHAL_OTA_H__

#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief OTA file information structure
     */
    typedef struct
    {
        char *url;      /**< Firmware download URL */
        char *md5;      /**< MD5 checksum of the firmware for integrity verification */
        quint32_t size; /**< Size of the firmware file in bytes */
    } Qhal_ota_file_info_t;

    /**
     * @brief OTA upgrade type enumeration
     */
    typedef enum
    {
        QHAL_OTA_TYPE_MODULE = 0, /**< Module OTA upgrade (upgrades the communication module firmware) */
        QHAL_OTA_TYPE_MCU = 1     /**< MCU OTA upgrade (upgrades the microcontroller firmware) */
    } Qhal_otaType_e;

    /**
     * @brief Get the maximum size of OTA firmware
     * @param[in] type OTA type (module or MCU)
     * @return Maximum allowed OTA image size in bytes
     * @note This API is used to obtain the maximum file limit allowed for OTA firmware.
     *       The returned value indicates the maximum firmware size that can be handled.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    quint32_t Qhal_ota_getMaxSize(Qhal_otaType_e type);

    /**
     * @brief Start downloading OTA
     * @param[in] type OTA type (module or MCU)
     * @param[in] pdpcid Profile index for network connectivity
     * @param[in] info OTA image information array containing download URLs and metadata
     * @param[in] count Number of OTA images to download
     * @param[in] sourceVer Source firmware version string
     * @param[in] targetVer Target firmware version string
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note In this API, you need to complete the preparation work before OTA download,
     *       such as flash erasure and initialization of OTA storage area.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ota_start(Qhal_otaType_e type, quint8_t pdpcid, Qhal_ota_file_info_t info[], quint8_t count, char *sourceVer, char *targetVer);

    /**
     * @brief OTA data storage
     * @param[in] type OTA type (module or MCU)
     * @param[in] offset OTA image offset in bytes from the beginning of the firmware
     * @param[in] data Pointer to OTA image data buffer
     * @param[in] len Length of OTA image data in bytes
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note In this API, you need to complete operations such as writing firmware data to storage.
     *       The data should be written to the appropriate location based on the offset.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ota_process(Qhal_otaType_e type, quint32_t offset, quint8_t *data, quint32_t len);

    /**
     * @brief OTA download completed (Applies to modules only)
     * @param[in] result Upgrade result (TRUE for success, FALSE for failure)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note In this API, you need to set the BootLoader flag and perform device reset operations.
     *       The system will reboot and the bootloader will perform the actual firmware upgrade.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ota_end(qbool result);

    /**
     * @brief Read the contents of the OTA partition
     * @param[in] type OTA type (module or MCU)
     * @param[in] offset OTA image offset in bytes from the beginning of the firmware
     * @param[out] data Pointer to buffer to store OTA image data
     * @param[in] len Length of data to read in bytes
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used to read the contents of the image in the OTA partition.
     *       It can be used for verification or recovery purposes.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(required) BLE_Open(required)
     */
    oprt_ret Qhal_ota_getData(Qhal_otaType_e type, quint32_t offset, quint8_t *data, quint32_t len);

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_OTA_H__ */