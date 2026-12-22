/*****************************************************************/ /**
 * @file    qosa_ble_sig.h
 * @brief   Bluetooth SIG Assigned Numbers — GAP Appearance values and
 *          standard 16-bit UUIDs for BLE services, characteristics,
 *          and descriptors.
 *
 *          All constants defined here are per Bluetooth SIG assigned
 *          numbers and are platform-independent. Applications should
 *          use these macros instead of defining their own or including
 *          vendor SDK headers directly.
 *
 *          Included by @ref qosa_ble.h — no separate include needed.
 *
 * @author  marvin.ning@quectel.com
 * @date    2026-07-13
 * @copyright Quectel Wireless Solution, Co., Ltd.
 **********************************************************************/

#ifndef QOSA_BLE_SIG_H
#define QOSA_BLE_SIG_H

#include "qosa_def.h"

#ifdef __cplusplus
extern "C" {
#endif

/*===========================================================================
 * GAP Appearance Values
 *
 * Bluetooth Core Specification Supplement, Part A, Section 1.12.
 * Used in @ref qosa_ble_cfg_t::device_appearance and in the Appearance
 * AD data type (@ref QOSA_BLE_GAP_AD_TYPE_APPEARANCE).
 *
 * Values are organized by category (top 6 bits = category, lower 10 bits
 * = sub-category). Categories match the BT SIG GAP Appearance taxonomy.
 *==========================================================================*/

/** @defgroup QOSA_BLE_APPEARANCE GAP Device Appearance Values
 * @brief Bluetooth SIG GAP Appearance assigned numbers.
 * @{
 */

/** @name Uncategorized */
#define QOSA_BLE_APPEARANCE_UNKNOWN                     0x0000U  /**< Unknown / unspecified */

/** @name Phone (Category 1: 0x0040-0x007F) */
#define QOSA_BLE_APPEARANCE_GENERIC_PHONE               0x0040U  /**< Generic Phone */

/** @name Computer (Category 2: 0x0080-0x00BF) */
#define QOSA_BLE_APPEARANCE_GENERIC_COMPUTER            0x0080U  /**< Generic Computer */

/** @name Watch (Category 3: 0x00C0-0x00FF) */
#define QOSA_BLE_APPEARANCE_GENERIC_WATCH               0x00C0U  /**< Generic Watch */
#define QOSA_BLE_APPEARANCE_WATCH_SPORTS                0x00C1U  /**< Watch: Sports Watch */
#define QOSA_BLE_APPEARANCE_WATCH_SMARTWATCH            0x00C2U  /**< Watch: Smartwatch */

/** @name Clock (Category 4: 0x0100-0x013F) */
#define QOSA_BLE_APPEARANCE_GENERIC_CLOCK               0x0100U  /**< Generic Clock */

/** @name Display (Category 5: 0x0140-0x017F) */
#define QOSA_BLE_APPEARANCE_GENERIC_DISPLAY             0x0140U  /**< Generic Display */

/** @name Remote Control (Category 6: 0x0180-0x01BF) */
#define QOSA_BLE_APPEARANCE_GENERIC_REMOTE_CONTROL      0x0180U  /**< Generic Remote Control */

/** @name Eye-glasses (Category 7: 0x01C0-0x01FF) */
#define QOSA_BLE_APPEARANCE_GENERIC_EYE_GLASSES         0x01C0U  /**< Generic Eye-glasses */

/** @name Tag (Category 8: 0x0200-0x023F) */
#define QOSA_BLE_APPEARANCE_GENERIC_TAG                 0x0200U  /**< Generic Tag */

/** @name Keyring (Category 9: 0x0240-0x027F) */
#define QOSA_BLE_APPEARANCE_GENERIC_KEYRING             0x0240U  /**< Generic Keyring */

/** @name Media Player (Category 10: 0x0280-0x02BF) */
#define QOSA_BLE_APPEARANCE_GENERIC_MEDIA_PLAYER        0x0280U  /**< Generic Media Player */

/** @name Barcode Scanner (Category 11: 0x02C0-0x02FF) */
#define QOSA_BLE_APPEARANCE_GENERIC_BARCODE_SCANNER     0x02C0U  /**< Generic Barcode Scanner */

/** @name Thermometer (Category 12: 0x0300-0x033F) */
#define QOSA_BLE_APPEARANCE_GENERIC_THERMOMETER         0x0300U  /**< Generic Thermometer */
#define QOSA_BLE_APPEARANCE_THERMOMETER_EAR             0x0301U  /**< Thermometer: Ear */

/** @name Heart Rate Sensor (Category 13: 0x0340-0x037F) */
#define QOSA_BLE_APPEARANCE_GENERIC_HEART_RATE_SENSOR   0x0340U  /**< Generic Heart Rate Sensor */
#define QOSA_BLE_APPEARANCE_HEART_RATE_BELT             0x0341U  /**< Heart Rate Sensor: Heart Rate Belt */

/** @name Blood Pressure (Category 14: 0x0380-0x03BF) */
#define QOSA_BLE_APPEARANCE_GENERIC_BLOOD_PRESSURE      0x0380U  /**< Generic Blood Pressure */
#define QOSA_BLE_APPEARANCE_BLOOD_PRESSURE_ARM          0x0381U  /**< Blood Pressure: Arm */
#define QOSA_BLE_APPEARANCE_BLOOD_PRESSURE_WRIST        0x0382U  /**< Blood Pressure: Wrist */

/** @name Human Interface Device (Category 15: 0x03C0-0x03FF) */
#define QOSA_BLE_APPEARANCE_GENERIC_HID                 0x03C0U  /**< Generic Human Interface Device (HID) */
#define QOSA_BLE_APPEARANCE_HID_KEYBOARD                0x03C1U  /**< HID: Keyboard */
#define QOSA_BLE_APPEARANCE_HID_MOUSE                   0x03C2U  /**< HID: Mouse */
#define QOSA_BLE_APPEARANCE_HID_JOYSTICK                0x03C3U  /**< HID: Joystick */
#define QOSA_BLE_APPEARANCE_HID_GAMEPAD                 0x03C4U  /**< HID: Gamepad */
#define QOSA_BLE_APPEARANCE_HID_DIGITIZER_TABLET        0x03C5U  /**< HID: Digitizer Tablet */
#define QOSA_BLE_APPEARANCE_HID_CARD_READER             0x03C6U  /**< HID: Card Reader */
#define QOSA_BLE_APPEARANCE_HID_DIGITAL_PEN             0x03C7U  /**< HID: Digital Pen */
#define QOSA_BLE_APPEARANCE_HID_BARCODE_SCANNER         0x03C8U  /**< HID: Barcode Scanner */
#define QOSA_BLE_APPEARANCE_HID_GESTURE_CONTROL         0x03C9U  /**< HID: Gesture Control Device */

/** @name Glucose Meter (Category 16: 0x0400-0x043F) */
#define QOSA_BLE_APPEARANCE_GENERIC_GLUCOSE             0x0400U  /**< Generic Glucose Meter */

/** @name Running / Walking Sensor (Category 17: 0x0440-0x047F) */
#define QOSA_BLE_APPEARANCE_GENERIC_RUNNING_WALKING     0x0440U  /**< Generic Running/Walking Sensor */
#define QOSA_BLE_APPEARANCE_RUNNING_WALKING_IN_SHOE     0x0441U  /**< Running/Walking: In-Shoe */
#define QOSA_BLE_APPEARANCE_RUNNING_WALKING_ON_SHOE     0x0442U  /**< Running/Walking: On-Shoe */
#define QOSA_BLE_APPEARANCE_RUNNING_WALKING_ON_HIP      0x0443U  /**< Running/Walking: On-Hip */

/** @name Cycling (Category 18: 0x0480-0x04BF) */
#define QOSA_BLE_APPEARANCE_GENERIC_CYCLING             0x0480U  /**< Generic Cycling */
#define QOSA_BLE_APPEARANCE_CYCLING_COMPUTER            0x0481U  /**< Cycling: Cycling Computer */
#define QOSA_BLE_APPEARANCE_CYCLING_SPEED_SENSOR        0x0482U  /**< Cycling: Speed Sensor */
#define QOSA_BLE_APPEARANCE_CYCLING_CADENCE_SENSOR      0x0483U  /**< Cycling: Cadence Sensor */
#define QOSA_BLE_APPEARANCE_CYCLING_POWER_SENSOR        0x0484U  /**< Cycling: Power Sensor */
#define QOSA_BLE_APPEARANCE_CYCLING_SPEED_CADENCE       0x0485U  /**< Cycling: Speed and Cadence Sensor */

/** @name Control Device (Category 19: 0x04C0-0x04FF) */
#define QOSA_BLE_APPEARANCE_GENERIC_CONTROL_DEVICE      0x04C0U  /**< Generic Control Device */

/** @name Network Device (Category 20: 0x0500-0x053F) */
#define QOSA_BLE_APPEARANCE_GENERIC_NETWORK_DEVICE      0x0500U  /**< Generic Network Device */

/** @name Sensor (Category 21: 0x0540-0x057F) */
#define QOSA_BLE_APPEARANCE_GENERIC_SENSOR              0x0540U  /**< Generic Sensor */

/** @name Pulse Oximeter (Category 48: 0x0C00-0x0C3F) */
#define QOSA_BLE_APPEARANCE_GENERIC_PULSE_OXIMETER      0x0C00U  /**< Generic Pulse Oximeter */
#define QOSA_BLE_APPEARANCE_PULSE_OXIMETER_FINGERTIP    0x0C01U  /**< Pulse Oximeter: Fingertip */
#define QOSA_BLE_APPEARANCE_PULSE_OXIMETER_WRIST        0x0C02U  /**< Pulse Oximeter: Wrist Worn */

/** @name Weight Scale (Category 49: 0x0C40-0x0C7F) */
#define QOSA_BLE_APPEARANCE_GENERIC_WEIGHT_SCALE        0x0C40U  /**< Generic Weight Scale */

/** @name Personal Mobility Device (Category 50: 0x0C80-0x0CBF) */
#define QOSA_BLE_APPEARANCE_GENERIC_PMD                 0x0C80U  /**< Generic Personal Mobility Device */
#define QOSA_BLE_APPEARANCE_PMD_POWERED_WHEELCHAIR      0x0C81U  /**< PMD: Powered Wheelchair */
#define QOSA_BLE_APPEARANCE_PMD_MOBILITY_SCOOTER        0x0C82U  /**< PMD: Mobility Scooter */

/** @name Continuous Glucose Monitor (Category 51: 0x0CC0-0x0CFF) */
#define QOSA_BLE_APPEARANCE_GENERIC_CGM                 0x0CC0U  /**< Generic Continuous Glucose Monitor */

/** @name Insulin Pump (Category 52: 0x0D00-0x0D3F) */
#define QOSA_BLE_APPEARANCE_GENERIC_INSULIN_PUMP        0x0D00U  /**< Generic Insulin Pump */
#define QOSA_BLE_APPEARANCE_INSULIN_PUMP_DURABLE        0x0D01U  /**< Insulin Pump: Durable Pump */
#define QOSA_BLE_APPEARANCE_INSULIN_PUMP_PATCH          0x0D02U  /**< Insulin Pump: Patch Pump (with CGM) */
#define QOSA_BLE_APPEARANCE_INSULIN_PEN                 0x0D03U  /**< Insulin Pen */
#define QOSA_BLE_APPEARANCE_INSULIN_PUMP_DISPLAY        0x0D04U  /**< Insulin Pump: with Display */

/** @name Medication Delivery (Category 53: 0x0D40-0x0D7F) */
#define QOSA_BLE_APPEARANCE_GENERIC_MEDICATION_DELIVERY 0x0D40U  /**< Generic Medication Delivery */

/** @name Outdoor Sports Activity (Category 81: 0x1440-0x147F) */
#define QOSA_BLE_APPEARANCE_GENERIC_OUTDOOR_SPORTS      0x1440U  /**< Generic Outdoor Sports Activity */
#define QOSA_BLE_APPEARANCE_OUTDOOR_SPORTS_LOC_DISP     0x1441U  /**< Outdoor Sports: Location Display Device */
#define QOSA_BLE_APPEARANCE_OUTDOOR_SPORTS_LOC_NAV      0x1442U  /**< Outdoor Sports: Location and Navigation Device */
#define QOSA_BLE_APPEARANCE_OUTDOOR_SPORTS_LOC_POD      0x1443U  /**< Outdoor Sports: Location Pod */
#define QOSA_BLE_APPEARANCE_OUTDOOR_SPORTS_LOC_NAV_POD  0x1444U  /**< Outdoor Sports: Location and Navigation Pod */

/** @name Environmental Sensor (Category 89: 0x1640-0x167F) */
#define QOSA_BLE_APPEARANCE_GENERIC_ENV_SENSOR          0x1640U  /**< Generic Environmental Sensor */

/** @} End QOSA_BLE_APPEARANCE */

/*===========================================================================
 * GAP Advertising Data Flags
 *
 * Bluetooth Core Spec v5.x, Vol 3, Part C, §11.1.3.
 * Bit definitions for AD Type = 0x01 (Flags) in advertising data.
 * Multiple flags may be combined with bitwise OR.
 *==========================================================================*/

/** @defgroup QOSA_BLE_GAP_AD_FLAG GAP Advertising Data Flag Bits
 * @brief Bit definitions for the Flags AD type (0x01).
 * @{
 */
typedef enum {
    QOSA_BLE_GAP_AD_FLAG_LE_LIMITED_DISCOVERABLE    = 0x01,  /**< LE Limited Discoverable Mode */
    QOSA_BLE_GAP_AD_FLAG_LE_GENERAL_DISCOVERABLE    = 0x02,  /**< LE General Discoverable Mode */
    QOSA_BLE_GAP_AD_FLAG_BR_EDR_NOT_SUPPORTED       = 0x04,  /**< BR/EDR Not Supported */
    QOSA_BLE_GAP_AD_FLAG_SIMUL_LE_BR_EDR_CONTROLLER = 0x08,  /**< Simultaneous LE and BR/EDR (Controller) */
    QOSA_BLE_GAP_AD_FLAG_SIMUL_LE_BR_EDR_HOST       = 0x10,  /**< Simultaneous LE and BR/EDR (Host) */
} qosa_ble_gap_ad_flag_e;
/** @} End QOSA_BLE_GAP_AD_FLAG */

/*===========================================================================
 * Standard BLE 16-bit UUIDs (Bluetooth SIG Assigned Numbers)
 *
 * https://www.bluetooth.com/specifications/assigned-numbers/
 *
 * Naming convention:
 * - QOSA_BLE_UUID_SVC_*   : GATT Service UUIDs        (0x18xx)
 * - QOSA_BLE_UUID_CHAR_*  : GATT Characteristic UUIDs  (0x2Axx)
 * - QOSA_BLE_UUID_DESC_*  : GATT Descriptor UUIDs      (0x29xx)
 * - QOSA_BLE_UUID_DECL_*  : GATT Attribute Type UUIDs  (0x28xx)
 *==========================================================================*/

/** @defgroup QOSA_BLE_UUID_SIG Standard 16-bit SIG UUIDs
 * @brief Bluetooth SIG assigned 16-bit UUID constants.
 * @{
 */

/* ---- GATT Attribute Type Declarations (0x28xx) ---- */
#define QOSA_BLE_UUID_DECL_PRIMARY_SVC           0x2800U  /**< GATT Primary Service Declaration */
#define QOSA_BLE_UUID_DECL_SECONDARY_SVC         0x2801U  /**< GATT Secondary Service Declaration */
#define QOSA_BLE_UUID_DECL_INCLUDE               0x2802U  /**< GATT Include Declaration */
#define QOSA_BLE_UUID_DECL_CHAR                  0x2803U  /**< GATT Characteristic Declaration */

/* ---- GATT Descriptors (0x29xx) ---- */
#define QOSA_BLE_UUID_DESC_CHAR_EXT_PROPS        0x2900U  /**< Characteristic Extended Properties */
#define QOSA_BLE_UUID_DESC_CHAR_USER_DESC        0x2901U  /**< Characteristic User Description */
#define QOSA_BLE_UUID_DESC_CCCD                  0x2902U  /**< Client Characteristic Configuration Descriptor */
#define QOSA_BLE_UUID_DESC_SCCD                  0x2903U  /**< Server Characteristic Configuration Descriptor */
#define QOSA_BLE_UUID_DESC_CHAR_PRESENT_FORMAT   0x2904U  /**< Characteristic Presentation Format */
#define QOSA_BLE_UUID_DESC_CHAR_AGGREGATE_FORMAT 0x2905U  /**< Characteristic Aggregate Format */
#define QOSA_BLE_UUID_DESC_VALID_RANGE           0x2906U  /**< Valid Range */
#define QOSA_BLE_UUID_DESC_EXT_REPORT_REF        0x2907U  /**< External Report Reference */
#define QOSA_BLE_UUID_DESC_REPORT_REF            0x2908U  /**< Report Reference */

/* ---- GATT Services (0x18xx) ---- */
#define QOSA_BLE_UUID_SVC_GAP                    0x1800U  /**< Generic Access Profile */
#define QOSA_BLE_UUID_SVC_GATT                   0x1801U  /**< Generic Attribute Profile */
#define QOSA_BLE_UUID_SVC_IMMEDIATE_ALERT        0x1802U  /**< Immediate Alert */
#define QOSA_BLE_UUID_SVC_LINK_LOSS              0x1803U  /**< Link Loss */
#define QOSA_BLE_UUID_SVC_TX_POWER               0x1804U  /**< TX Power */
#define QOSA_BLE_UUID_SVC_CURRENT_TIME           0x1805U  /**< Current Time */
#define QOSA_BLE_UUID_SVC_REF_TIME_UPDATE        0x1806U  /**< Reference Time Update */
#define QOSA_BLE_UUID_SVC_NEXT_DST_CHANGE        0x1807U  /**< Next DST Change */
#define QOSA_BLE_UUID_SVC_GLUCOSE                0x1808U  /**< Glucose */
#define QOSA_BLE_UUID_SVC_HEALTH_THERMOMETER     0x1809U  /**< Health Thermometer */
#define QOSA_BLE_UUID_SVC_DEVICE_INFO            0x180AU  /**< Device Information */
#define QOSA_BLE_UUID_SVC_HEART_RATE             0x180DU  /**< Heart Rate */
#define QOSA_BLE_UUID_SVC_PHONE_ALERT_STATUS     0x180EU  /**< Phone Alert Status */
#define QOSA_BLE_UUID_SVC_BATTERY                0x180FU  /**< Battery Service */
#define QOSA_BLE_UUID_SVC_BLOOD_PRESSURE         0x1810U  /**< Blood Pressure */
#define QOSA_BLE_UUID_SVC_ALERT_NOTIFICATION     0x1811U  /**< Alert Notification */
#define QOSA_BLE_UUID_SVC_HID                    0x1812U  /**< Human Interface Device */
#define QOSA_BLE_UUID_SVC_SCAN_PARAMETERS        0x1813U  /**< Scan Parameters */
#define QOSA_BLE_UUID_SVC_RUNNING_SPEED_CADENCE  0x1814U  /**< Running Speed and Cadence */
#define QOSA_BLE_UUID_SVC_AUTOMATION_IO          0x1815U  /**< Automation IO */
#define QOSA_BLE_UUID_SVC_CYCLING_SPEED_CADENCE  0x1816U  /**< Cycling Speed and Cadence */
#define QOSA_BLE_UUID_SVC_CYCLING_POWER          0x1818U  /**< Cycling Power */
#define QOSA_BLE_UUID_SVC_LOCATION_NAVIGATION    0x1819U  /**< Location and Navigation */
#define QOSA_BLE_UUID_SVC_ENVIRONMENTAL_SENSING  0x181AU  /**< Environmental Sensing */
#define QOSA_BLE_UUID_SVC_BODY_COMPOSITION       0x181BU  /**< Body Composition */
#define QOSA_BLE_UUID_SVC_USER_DATA              0x181CU  /**< User Data */
#define QOSA_BLE_UUID_SVC_WEIGHT_SCALE           0x181DU  /**< Weight Scale */
#define QOSA_BLE_UUID_SVC_BOND_MANAGEMENT        0x181EU  /**< Bond Management */
#define QOSA_BLE_UUID_SVC_CONT_GLUCOSE_MONITOR   0x181FU  /**< Continuous Glucose Monitoring */
#define QOSA_BLE_UUID_SVC_INSULIN_DELIVERY       0x183AU  /**< Insulin Delivery */
#define QOSA_BLE_UUID_SVC_PULSE_OXIMETER         0x1822U  /**< Pulse Oximeter */

/* ---- GATT Characteristics (0x2Axx) ---- */
#define QOSA_BLE_UUID_CHAR_DEVICE_NAME           0x2A00U  /**< Device Name */
#define QOSA_BLE_UUID_CHAR_APPEARANCE            0x2A01U  /**< Appearance */
#define QOSA_BLE_UUID_CHAR_PERIPH_PRIV_FLAG      0x2A02U  /**< Peripheral Privacy Flag */
#define QOSA_BLE_UUID_CHAR_RECONN_ADDR           0x2A03U  /**< Reconnection Address */
#define QOSA_BLE_UUID_CHAR_PERIPH_PREF_CONN_PARAM 0x2A04U /**< Peripheral Preferred Connection Parameters */
#define QOSA_BLE_UUID_CHAR_SVC_CHANGED           0x2A05U  /**< Service Changed */
#define QOSA_BLE_UUID_CHAR_ALERT_LEVEL           0x2A06U  /**< Alert Level */
#define QOSA_BLE_UUID_CHAR_TX_POWER_LEVEL        0x2A07U  /**< TX Power Level */
#define QOSA_BLE_UUID_CHAR_DATE_TIME             0x2A08U  /**< Date Time */
#define QOSA_BLE_UUID_CHAR_BATTERY_LEVEL         0x2A19U  /**< Battery Level */
#define QOSA_BLE_UUID_CHAR_GLUCOSE_MEASUREMENT   0x2A18U  /**< Glucose Measurement */
#define QOSA_BLE_UUID_CHAR_GLUCOSE_MEAS_CONTEXT  0x2A34U  /**< Glucose Measurement Context */
#define QOSA_BLE_UUID_CHAR_GLUCOSE_FEATURE       0x2A51U  /**< Glucose Feature */
#define QOSA_BLE_UUID_CHAR_RACP                  0x2A52U  /**< Record Access Control Point */
#define QOSA_BLE_UUID_CHAR_MODEL_NUMBER          0x2A24U  /**< Model Number String */
#define QOSA_BLE_UUID_CHAR_SERIAL_NUMBER         0x2A25U  /**< Serial Number String */
#define QOSA_BLE_UUID_CHAR_FIRMWARE_REV          0x2A26U  /**< Firmware Revision String */
#define QOSA_BLE_UUID_CHAR_HARDWARE_REV          0x2A27U  /**< Hardware Revision String */
#define QOSA_BLE_UUID_CHAR_SOFTWARE_REV          0x2A28U  /**< Software Revision String */
#define QOSA_BLE_UUID_CHAR_MANUFACTURER_NAME     0x2A29U  /**< Manufacturer Name String */
#define QOSA_BLE_UUID_CHAR_IEEE_REG_CERT         0x2A2AU  /**< IEEE 11073-20601 Regulatory Certification Data List */
#define QOSA_BLE_UUID_CHAR_PNP_ID                0x2A50U  /**< PnP ID */
#define QOSA_BLE_UUID_CHAR_SYSTEM_ID             0x2A23U  /**< System ID */
#define QOSA_BLE_UUID_CHAR_REPORT_MAP            0x2A4BU  /**< Report Map */
#define QOSA_BLE_UUID_CHAR_REPORT                0x2A4DU  /**< Report */
#define QOSA_BLE_UUID_CHAR_HID_INFO              0x2A4AU  /**< HID Information */
#define QOSA_BLE_UUID_CHAR_HID_CONTROL_POINT     0x2A4CU  /**< HID Control Point */
#define QOSA_BLE_UUID_CHAR_PROTOCOL_MODE         0x2A4EU  /**< Protocol Mode */
#define QOSA_BLE_UUID_CHAR_BOOT_KEYBOARD_INPUT   0x2A22U  /**< Boot Keyboard Input Report */
#define QOSA_BLE_UUID_CHAR_BOOT_KEYBOARD_OUTPUT  0x2A32U  /**< Boot Keyboard Output Report */
#define QOSA_BLE_UUID_CHAR_BOOT_MOUSE_INPUT      0x2A33U  /**< Boot Mouse Input Report */
#define QOSA_BLE_UUID_CHAR_HEART_RATE_MEAS       0x2A37U  /**< Heart Rate Measurement */
#define QOSA_BLE_UUID_CHAR_HEART_RATE_BODY_LOC   0x2A38U  /**< Body Sensor Location */
#define QOSA_BLE_UUID_CHAR_HEART_RATE_CONTROL    0x2A39U  /**< Heart Rate Control Point */
#define QOSA_BLE_UUID_CHAR_TEMP_MEASUREMENT      0x2A1CU  /**< Temperature Measurement */
#define QOSA_BLE_UUID_CHAR_TEMP_TYPE             0x2A1DU  /**< Temperature Type */
#define QOSA_BLE_UUID_CHAR_INTERMEDIATE_TEMP     0x2A1EU  /**< Intermediate Temperature */
#define QOSA_BLE_UUID_CHAR_MEASUREMENT_INTERVAL  0x2A21U  /**< Measurement Interval */
#define QOSA_BLE_UUID_CHAR_BLOOD_PRESSURE_MEAS   0x2A35U  /**< Blood Pressure Measurement */
#define QOSA_BLE_UUID_CHAR_BLOOD_PRESSURE_FEATURE 0x2A49U /**< Blood Pressure Feature */
#define QOSA_BLE_UUID_CHAR_CSC_MEASUREMENT       0x2A5BU  /**< CSC Measurement */
#define QOSA_BLE_UUID_CHAR_CSC_FEATURE           0x2A5CU  /**< CSC Feature */
#define QOSA_BLE_UUID_CHAR_RSC_MEASUREMENT       0x2A53U  /**< RSC Measurement */
#define QOSA_BLE_UUID_CHAR_RSC_FEATURE           0x2A54U  /**< RSC Feature */
#define QOSA_BLE_UUID_CHAR_CURRENT_TIME          0x2A2BU  /**< Current Time */
#define QOSA_BLE_UUID_CHAR_LOCAL_TIME_INFO       0x2A0FU  /**< Local Time Information */
#define QOSA_BLE_UUID_CHAR_WEIGHT_MEASUREMENT    0x2A9DU  /**< Weight Measurement */
#define QOSA_BLE_UUID_CHAR_WEIGHT_FEATURE        0x2A9EU  /**< Weight Scale Feature */

/** @} End QOSA_BLE_UUID_SIG */

/*===========================================================================
 * Company Identifiers (Bluetooth SIG Assigned Numbers)
 *
 * https://www.bluetooth.com/specifications/assigned-numbers/company-identifiers/
 * Used in Manufacturer Specific Data AD type
 * (@ref QOSA_BLE_GAP_AD_TYPE_MFG_DATA, 0xFF).
 *==========================================================================*/

/** @defgroup QOSA_BLE_COMPANY_ID Bluetooth SIG Company Identifiers
 * @brief 16-bit Company Identifiers assigned by the Bluetooth SIG.
 * @{
 */

#define QOSA_BLE_COMPANY_ID_QUECTEL                0x00D7U  /**< Quectel Wireless Solutions Co., Ltd. */
#define QOSA_BLE_COMPANY_ID_APPLE                  0x004CU  /**< Apple, Inc. */
#define QOSA_BLE_COMPANY_ID_GOOGLE                 0x00E0U  /**< Google LLC */
#define QOSA_BLE_COMPANY_ID_MICROSOFT              0x0006U  /**< Microsoft Corporation */
#define QOSA_BLE_COMPANY_ID_SAMSUNG                0x0075U  /**< Samsung Electronics Co., Ltd. */
#define QOSA_BLE_COMPANY_ID_NORDIC                 0x0059U  /**< Nordic Semiconductor ASA */
#define QOSA_BLE_COMPANY_ID_TEXAS_INSTRUMENTS      0x000DU  /**< Texas Instruments, Inc. */
#define QOSA_BLE_COMPANY_ID_STMICRO                0x0030U  /**< STMicroelectronics */
#define QOSA_BLE_COMPANY_ID_SILICON_LABS           0x02F0U  /**< Silicon Laboratories */
#define QOSA_BLE_COMPANY_ID_ESPRESSIF              0x02E5U  /**< Espressif Systems (Shanghai) Co., Ltd. */
#define QOSA_BLE_COMPANY_ID_DIALOG                 0x00D2U  /**< Dialog Semiconductor */
#define QOSA_BLE_COMPANY_ID_REALTEK                0x005DU  /**< Realtek Semiconductor Corp. */
#define QOSA_BLE_COMPANY_ID_QUALCOMM               0x001DU  /**< Qualcomm Technologies International, Ltd. */
#define QOSA_BLE_COMPANY_ID_HUAWEI                 0x00E8U  /**< Huawei Technologies Co., Ltd. */
#define QOSA_BLE_COMPANY_ID_XIAOMI                 0x0387U  /**< Xiaomi Inc. */
#define QOSA_BLE_COMPANY_ID_FITBIT                 0x018FU  /**< Fitbit, Inc. */
#define QOSA_BLE_COMPANY_ID_GARMIN                 0x0087U  /**< Garmin International, Inc. */
#define QOSA_BLE_COMPANY_ID_BOSE                   0x009EU  /**< Bose Corporation */
#define QOSA_BLE_COMPANY_ID_SONY                   0x012DU  /**< Sony Corporation */

/** @} End QOSA_BLE_COMPANY_ID */

/*===========================================================================
 * HCI Error Codes — Disconnect Reason Codes
 *
 * Bluetooth Core Specification v5.x, Vol 2, Part D, §7.7.5.
 * These codes appear in HCI_Disconnection_Complete events and are
 * forwarded to the application in @ref QOSA_BLE_EVT_DISC.
 *==========================================================================*/

/** @defgroup QOSA_BLE_HCI_ERR HCI Error / Disconnect Reason Codes
 * @brief Standard HCI error codes per Bluetooth Core Specification.
 * @{
 */

#define QOSA_BLE_HCI_ERR_SUCCESS                        0x00U  /**< Success (not a disconnect reason) */
#define QOSA_BLE_HCI_ERR_UNKNOWN_HCI_CMD                0x01U  /**< Unknown HCI Command */
#define QOSA_BLE_HCI_ERR_UNKNOWN_CONN_ID                0x02U  /**< Unknown Connection Identifier */
#define QOSA_BLE_HCI_ERR_HW_FAILURE                     0x03U  /**< Hardware Failure */
#define QOSA_BLE_HCI_ERR_PAGE_TIMEOUT                   0x04U  /**< Page Timeout */
#define QOSA_BLE_HCI_ERR_AUTH_FAILURE                   0x05U  /**< Authentication Failure */
#define QOSA_BLE_HCI_ERR_PIN_KEY_MISSING                0x06U  /**< PIN or Key Missing */
#define QOSA_BLE_HCI_ERR_MEM_CAPACITY_EXCEEDED          0x07U  /**< Memory Capacity Exceeded */
#define QOSA_BLE_HCI_ERR_CONN_TIMEOUT                   0x08U  /**< Connection Timeout */
#define QOSA_BLE_HCI_ERR_CONN_LIMIT_EXCEEDED            0x09U  /**< Connection Limit Exceeded */
#define QOSA_BLE_HCI_ERR_SYNC_CONN_LIMIT_EXCEEDED       0x0AU  /**< Synchronous Connection Limit Exceeded */
#define QOSA_BLE_HCI_ERR_ACL_CONN_EXISTS                0x0BU  /**< ACL Connection Already Exists */
#define QOSA_BLE_HCI_ERR_CMD_DISALLOWED                 0x0CU  /**< Command Disallowed */
#define QOSA_BLE_HCI_ERR_CONN_REJ_LIMITED_RESOURCES     0x0DU  /**< Connection Rejected — Limited Resources */
#define QOSA_BLE_HCI_ERR_CONN_REJ_SECURITY              0x0EU  /**< Connection Rejected — Security Reasons */
#define QOSA_BLE_HCI_ERR_CONN_REJ_UNACCEPTABLE_BDADDR   0x0FU  /**< Connection Rejected — Unacceptable BD_ADDR */
#define QOSA_BLE_HCI_ERR_CONN_ACCEPT_TIMEOUT            0x10U  /**< Connection Accept Timeout Exceeded */
#define QOSA_BLE_HCI_ERR_UNSUPP_FEATURE_PARAM           0x11U  /**< Unsupported Feature or Parameter Value */
#define QOSA_BLE_HCI_ERR_INVALID_HCI_PARAM              0x12U  /**< Invalid HCI Command Parameters */
#define QOSA_BLE_HCI_ERR_REMOTE_USER_TERM               0x13U  /**< Remote User Terminated Connection */
#define QOSA_BLE_HCI_ERR_REMOTE_LOW_RESOURCES           0x14U  /**< Remote Terminated — Low Resources */
#define QOSA_BLE_HCI_ERR_REMOTE_POWER_OFF               0x15U  /**< Remote Terminated — Power Off */
#define QOSA_BLE_HCI_ERR_LOCAL_HOST_TERM                0x16U  /**< Connection Terminated by Local Host */
#define QOSA_BLE_HCI_ERR_REPEATED_ATTEMPTS              0x17U  /**< Repeated Attempts */
#define QOSA_BLE_HCI_ERR_PAIRING_NOT_ALLOWED            0x18U  /**< Pairing Not Allowed */
#define QOSA_BLE_HCI_ERR_UNKNOWN_LMP_PDU                0x19U  /**< Unknown LMP PDU */
#define QOSA_BLE_HCI_ERR_UNSUPP_REMOTE_FEATURE          0x1AU  /**< Unsupported Remote / LMP Feature */
#define QOSA_BLE_HCI_ERR_SCO_OFFSET_REJECTED            0x1BU  /**< SCO Offset Rejected */
#define QOSA_BLE_HCI_ERR_SCO_INTERVAL_REJECTED          0x1CU  /**< SCO Interval Rejected */
#define QOSA_BLE_HCI_ERR_SCO_AIR_MODE_REJECTED          0x1DU  /**< SCO Air Mode Rejected */
#define QOSA_BLE_HCI_ERR_INVALID_LMP_LL_PARAM           0x1EU  /**< Invalid LMP / LL Parameters */
#define QOSA_BLE_HCI_ERR_UNSPECIFIED                    0x1FU  /**< Unspecified Error */
#define QOSA_BLE_HCI_ERR_UNSUPP_LMP_LL_PARAM            0x20U  /**< Unsupported LMP / LL Parameter Value */
#define QOSA_BLE_HCI_ERR_ROLE_CHANGE_NOT_ALLOWED        0x21U  /**< Role Change Not Allowed */
#define QOSA_BLE_HCI_ERR_LMP_LL_RESP_TIMEOUT            0x22U  /**< LMP / LL Response Timeout */
#define QOSA_BLE_HCI_ERR_LMP_LL_COLLISION               0x23U  /**< LMP Error Transaction / LL Procedure Collision */
#define QOSA_BLE_HCI_ERR_LMP_PDU_NOT_ALLOWED            0x24U  /**< LMP PDU Not Allowed */
#define QOSA_BLE_HCI_ERR_ENCRYPT_MODE_NOT_ACCEPTABLE    0x25U  /**< Encryption Mode Not Acceptable */
#define QOSA_BLE_HCI_ERR_LINK_KEY_CANNOT_CHANGE         0x26U  /**< Link Key Cannot Be Changed */
#define QOSA_BLE_HCI_ERR_REQ_QOS_NOT_SUPPORTED          0x27U  /**< Requested QoS Not Supported */
#define QOSA_BLE_HCI_ERR_INSTANT_PASSED                 0x28U  /**< Instant Passed */
#define QOSA_BLE_HCI_ERR_PAIRING_UNIT_KEY_NOT_SUPP      0x29U  /**< Pairing With Unit Key Not Supported */
#define QOSA_BLE_HCI_ERR_DIFF_TRANSACTION_COLLISION     0x2AU  /**< Different Transaction Collision */
#define QOSA_BLE_HCI_ERR_QOS_UNACCEPTABLE_PARAM         0x2CU  /**< QoS Unacceptable Parameter */
#define QOSA_BLE_HCI_ERR_QOS_REJECTED                   0x2DU  /**< QoS Rejected */
#define QOSA_BLE_HCI_ERR_CHAN_CLASS_NOT_SUPPORTED       0x2EU  /**< Channel Classification Not Supported */
#define QOSA_BLE_HCI_ERR_INSUFFICIENT_SECURITY          0x2FU  /**< Insufficient Security */
#define QOSA_BLE_HCI_ERR_PARAM_OUT_OF_RANGE             0x30U  /**< Parameter Out of Mandatory Range */
#define QOSA_BLE_HCI_ERR_ROLE_SWITCH_PENDING            0x32U  /**< Role Switch Pending */
#define QOSA_BLE_HCI_ERR_RESERVED_SLOT_VIOLATION        0x34U  /**< Reserved Slot Violation */
#define QOSA_BLE_HCI_ERR_ROLE_SWITCH_FAILED             0x35U  /**< Role Switch Failed */
#define QOSA_BLE_HCI_ERR_EIR_TOO_LARGE                  0x36U  /**< Extended Inquiry Response Too Large */
#define QOSA_BLE_HCI_ERR_SSP_NOT_SUPPORTED_BY_HOST      0x37U  /**< Secure Simple Pairing Not Supported by Host */
#define QOSA_BLE_HCI_ERR_HOST_BUSY_PAIRING              0x38U  /**< Host Busy — Pairing */
#define QOSA_BLE_HCI_ERR_CONN_REJ_NO_SUITABLE_CHAN      0x39U  /**< Connection Rejected — No Suitable Channel */
#define QOSA_BLE_HCI_ERR_CONTROLLER_BUSY                0x3AU  /**< Controller Busy */
#define QOSA_BLE_HCI_ERR_UNACCEPTABLE_CONN_PARAM        0x3BU  /**< Unacceptable Connection Parameters */
#define QOSA_BLE_HCI_ERR_ADV_TIMEOUT                    0x3CU  /**< Advertising Timeout */
#define QOSA_BLE_HCI_ERR_CONN_TERM_MIC_FAILURE          0x3DU  /**< Connection Terminated — MIC Failure (LE) */
#define QOSA_BLE_HCI_ERR_CONN_FAILED_TO_ESTABLISH       0x3EU  /**< Connection Failed to be Established / Sync Timeout (LE) */
#define QOSA_BLE_HCI_ERR_MAC_CONN_FAILED                0x3FU  /**< MAC Connection Failed */
#define QOSA_BLE_HCI_ERR_COARSE_CLOCK_ADJ_REJECTED      0x40U  /**< Coarse Clock Adjustment Rejected */
#define QOSA_BLE_HCI_ERR_TYPE0_SUBMAP_NOT_DEFINED       0x41U  /**< Type0 Submap Not Defined */
#define QOSA_BLE_HCI_ERR_UNKNOWN_ADV_IDENTIFIER         0x42U  /**< Unknown Advertising Identifier */
#define QOSA_BLE_HCI_ERR_LIMIT_REACHED                  0x43U  /**< Limit Reached */
#define QOSA_BLE_HCI_ERR_OP_CANCELLED_BY_HOST           0x44U  /**< Operation Cancelled by Host */
#define QOSA_BLE_HCI_ERR_PACKET_TOO_LONG                0x45U  /**< Packet Too Long */

/** @} End QOSA_BLE_HCI_ERR */

#ifdef __cplusplus
}
#endif

#endif /* QOSA_BLE_SIG_H */
