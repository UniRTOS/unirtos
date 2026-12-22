/*****************************************************************/ /**
 * @file    qosa_ble.h
 * @brief   Cross-platform BLE abstraction API - public header.
 *
 *          Defines types, events, and API functions for BLE operations:
 *          open/close, advertising, scanning, connection, GATT server/client,
 *          GAP security pairing/bonding and TX power control.
 *
 *          Implemented by platform-specific adapter (e.g., qosa_ble.c for
 *          FR_306X, which bridges to the BTDM BLE stack).
 *
 * @author  marvin.ning@quectel.com
 * @date    2025-06-23
 * @copyright Quectel Wireless Solution, Co., Ltd.
 **********************************************************************/

#ifndef QOSA_BLE_H
#define QOSA_BLE_H

#include "qosa_def.h"

#ifdef __cplusplus
extern "C" {
#endif

/*===========================================================================
 * Constants
 *==========================================================================*/

/** @brief BLE device address length in bytes (fixed per Bluetooth spec). */
#define QOSA_BLE_ADDR_LEN           (6U)

/** @brief 16-bit UUID length in bytes. */
#define QOSA_BLE_UUID_16_LEN        (2U)

/** @brief 32-bit UUID length in bytes. */
#define QOSA_BLE_UUID_32_LEN        (4U)

/** @brief 128-bit UUID length in bytes. */
#define QOSA_BLE_UUID_128_LEN       (16U)

/** @brief Maximum UUID buffer length in bytes (equals 128-bit UUID length). */
#define QOSA_BLE_UUID_MAX_LEN       (QOSA_BLE_UUID_128_LEN)

/** @brief Maximum GAP device name length in bytes (excluding NUL terminator). */
#define QOSA_BLE_NAME_MAX_LEN       (32U)

/** @brief Maximum legacy advertising data length (31 bytes per Bluetooth spec). */
#define QOSA_BLE_ADV_DATA_MAX_LEN   (31U)

/** @brief Maximum extended advertising data length per ADV set (255 bytes per Bluetooth Core Spec v5.0, Vol 6, Part B). */
#define QOSA_BLE_EXT_ADV_DATA_MAX_LEN   (255U)

/** @brief Maximum number of simultaneous advertising sets (BLE 5.0 multi-adv). */
#define QOSA_BLE_MAX_ADV_SETS       (4U)

/** @brief Maximum number of devices in the Filter Accept List (White List). */
#define QOSA_BLE_WHITELIST_MAX_DEVICES   (8U)

/** @brief Sentinel value for an invalid advertising handle. */
#define QOSA_BLE_INVALID_ADV_HANDLE ((qosa_ble_adv_handle_t)0)

/** @brief Minimum ATT MTU value (23 bytes per Bluetooth spec). */
#define QOSA_BLE_ATT_MTU_MIN        (23U)

/** @brief Maximum ATT MTU value (517 bytes per Bluetooth spec). */
#define QOSA_BLE_ATT_MTU_MAX        (517U)

#include "qosa_ble_sig.h"

/**
 * @brief Maximum general-purpose data buffer length.
 *
 * Used as the default size for event payload buffers (e.g. @ref qosa_ble_evt_t::raw).
 */
#define QOSA_BLE_DATA_MAX_LEN       (512U)

/** @brief Sentinel value for an invalid local GATT attribute ID. */
#define QOSA_BLE_INVALID_ATTR_ID    (0xFFFFU)

/** @brief Sentinel value for an invalid / null connection handle. */
#define QOSA_BLE_INVALID_CONN       ((qosa_ble_conn_t)0)

/**
 * @brief GAP Advertising Data (AD) Type values.
 *
 * Defined in Bluetooth Assigned Numbers — Generic Access Profile,
 * section "Advertising Data Types".
 *
 * Each AD Structure in a BLE advertising packet has the format:
 *   [Length (1B)] [AD Type (1B)] [AD Data (N B)]
 *
 * These enum members replace magic numbers in advertising data arrays.
 */
typedef enum {
    QOSA_BLE_GAP_AD_TYPE_NONE = 0, /**< No AD type; invalid in a transmitted AD structure. */
    QOSA_BLE_GAP_AD_TYPE_FLAGS                       = 0x01,  /**< Flags (BR/EDR / LE support, etc.) */
    QOSA_BLE_GAP_AD_TYPE_INC_16BIT_SVC_UUID          = 0x02,  /**< Incomplete List of 16-bit Service Class UUIDs */
    QOSA_BLE_GAP_AD_TYPE_CMP_16BIT_SVC_UUID          = 0x03,  /**< Complete List of 16-bit Service Class UUIDs */
    QOSA_BLE_GAP_AD_TYPE_INC_32BIT_SVC_UUID          = 0x04,  /**< Incomplete List of 32-bit Service Class UUIDs */
    QOSA_BLE_GAP_AD_TYPE_CMP_32BIT_SVC_UUID          = 0x05,  /**< Complete List of 32-bit Service Class UUIDs */
    QOSA_BLE_GAP_AD_TYPE_INC_128BIT_SVC_UUID         = 0x06,  /**< Incomplete List of 128-bit Service Class UUIDs */
    QOSA_BLE_GAP_AD_TYPE_CMP_128BIT_SVC_UUID         = 0x07,  /**< Complete List of 128-bit Service Class UUIDs */
    QOSA_BLE_GAP_AD_TYPE_SHORT_NAME                  = 0x08,  /**< Shortened Local Name */
    QOSA_BLE_GAP_AD_TYPE_COMPLETE_NAME               = 0x09,  /**< Complete Local Name */
    QOSA_BLE_GAP_AD_TYPE_TX_POWER                    = 0x0A,  /**< TX Power Level (dBm) */
    QOSA_BLE_GAP_AD_TYPE_CLASS_OF_DEVICE             = 0x0D,  /**< Class of Device */
    QOSA_BLE_GAP_AD_TYPE_SIMPLE_PAIRING_HASH_C       = 0x0E,  /**< Simple Pairing Hash C */
    QOSA_BLE_GAP_AD_TYPE_SIMPLE_PAIRING_RAND_R       = 0x0F,  /**< Simple Pairing Randomizer R */
    QOSA_BLE_GAP_AD_TYPE_DEVICE_ID                   = 0x10,  /**< Device ID */
    QOSA_BLE_GAP_AD_TYPE_SMP_TK_VALUE                = 0x11,  /**< Security Manager TK Value */
    QOSA_BLE_GAP_AD_TYPE_SMP_OOB_FLAGS               = 0x12,  /**< Security Manager Out-of-Band Flags */
    QOSA_BLE_GAP_AD_TYPE_SLAVE_CONN_INTERVAL         = 0x14,  /**< Slave Connection Interval Range */
    QOSA_BLE_GAP_AD_TYPE_SVC_SOL_16BIT_UUID          = 0x15,  /**< List of 16-bit Service Solicitation UUIDs */
    QOSA_BLE_GAP_AD_TYPE_SERVICE_DATA_16BIT          = 0x16,  /**< Service Data — 16-bit UUID */
    QOSA_BLE_GAP_AD_TYPE_PUBLIC_TARGET_ADDR          = 0x17,  /**< Public Target Address */
    QOSA_BLE_GAP_AD_TYPE_RANDOM_TARGET_ADDR          = 0x18,  /**< Random Target Address */
    QOSA_BLE_GAP_AD_TYPE_APPEARANCE                  = 0x19,  /**< Appearance */
    QOSA_BLE_GAP_AD_TYPE_ADV_INTERVAL                = 0x1A,  /**< Advertising Interval */
    QOSA_BLE_GAP_AD_TYPE_LE_ADDR                     = 0x1B,  /**< LE Bluetooth Device Address */
    QOSA_BLE_GAP_AD_TYPE_LE_ROLE                     = 0x1C,  /**< LE Role */
    QOSA_BLE_GAP_AD_TYPE_URI                         = 0x24,  /**< Uniform Resource Identifier (URI) */
    QOSA_BLE_GAP_AD_TYPE_MFG_DATA                    = 0xFF,  /**< Manufacturer Specific Data */
} qosa_ble_gap_ad_type_e;

/**
 * @brief GAP Advertising Mode — 广播模式枚举.
 *
 * 定义 BLE 广播的可连接性和可扫描性组合，与平台 gap_adv_mode 语义一致.
 * 参考 Bluetooth Core Spec v5.x, Vol 3, Part C, §9.3.
 *
 * 未指定时默认使用 QOSA_BLE_ADV_MODE_UNDIRECT（可扫描可连接）.
 */
typedef enum {
    QOSA_BLE_ADV_MODE_NONE = 0, /**< Unspecified; qosa_ble_adv_t uses UNDIRECT. */
    /* ---- Legacy Advertising (0x01-0x06) ---- */
    QOSA_BLE_ADV_MODE_UNDIRECT                        = 0x01,  /**< 可扫描可连接（Legacy 非定向广播） */
    QOSA_BLE_ADV_MODE_DIRECT                          = 0x02,  /**< 可连接，高占空比定向广播，不可设置 adv_data */
    QOSA_BLE_ADV_MODE_NON_CONN_NON_SCAN               = 0x03,  /**< 不可连接不可扫描（纯广播） */
    QOSA_BLE_ADV_MODE_NON_CONN_SCAN                   = 0x04,  /**< 不可连接可扫描 */
    QOSA_BLE_ADV_MODE_HDC_DIRECT                      = 0x05,  /**< 可连接，高占空比定向广播，不可设置 adv_data */
    QOSA_BLE_ADV_MODE_BEACON                          = 0x06,  /**< 不可连接不可扫描（Beacon 模式） */

    /* ---- Extended Advertising (0x11-0x16) ---- */
    QOSA_BLE_ADV_MODE_EXTEND_CONN_UNDIRECT            = 0x11,  /**< Extended 可连接非定向广播 */
    QOSA_BLE_ADV_MODE_EXTEND_CONN_DIRECT              = 0x12,  /**< Extended 可连接定向广播 */
    QOSA_BLE_ADV_MODE_EXTEND_NON_CONN_SCAN            = 0x13,  /**< Extended 不可连接可扫描 */
    QOSA_BLE_ADV_MODE_EXTEND_NON_CONN_SCAN_DIRECT     = 0x14,  /**< Extended 不可连接可扫描定向 */
    QOSA_BLE_ADV_MODE_EXTEND_NON_CONN_NON_SCAN        = 0x15,  /**< Extended 不可连接不可扫描 */
    QOSA_BLE_ADV_MODE_EXTEND_NON_CONN_NON_SCAN_DIRECT = 0x16,  /**< Extended 不可连接不可扫描定向 */

    /* ---- Periodic Advertising (0x21-0x22) ---- */
    QOSA_BLE_ADV_MODE_PER_ADV_UNDIRECT                = 0x21,  /**< 周期性广播（非定向） */
    QOSA_BLE_ADV_MODE_PER_ADV_DIRECT                  = 0x22,  /**< 周期性广播（定向） */
} qosa_ble_adv_mode_e;

/**
 * @brief GAP Advertising Discoverability Mode — 广播可发现模式.
 *
 * Mirrors BTDM @ref gap_adv_disc_mode values for direct struct-layout compatibility.
 * - General: 持续可发现.
 * - Limited: 有限可发现（30s 超时自动停止）.
 * - Non-Disc: 不可发现模式.
 * - Beacon: Beacon 模式.
 */
typedef enum {
    QOSA_BLE_ADV_DISC_MODE_NON_DISC = 0,  /**< Non-Discoverable mode — host-layer filtered. */
    QOSA_BLE_ADV_DISC_MODE_GEN_DISC = 1,  /**< General Discoverable mode. */
    QOSA_BLE_ADV_DISC_MODE_LIM_DISC = 2,  /**< Limited Discoverable mode（自动超时停止）. */
    QOSA_BLE_ADV_DISC_MODE_BEACON   = 3,  /**< Beacon mode. */
} qosa_ble_adv_disc_mode_e;

/**
 * @brief GAP Advertising Filter Policy — 广播过滤策略.
 *
 * Controls which peer devices' scan / connection requests the link layer
 * responds to. Combines with the Filter Accept List (White List).
 * Values match BTDM @ref gap_adv_filter.
 */
typedef enum {
    QOSA_BLE_ADV_FILTER_SCAN_ANY_CON_ANY     = 0x00,  /**< Process scan & conn requests from all devices. */
    QOSA_BLE_ADV_FILTER_SCAN_WLST_CON_ANY    = 0x01,  /**< Scan requests: WL only; Conn requests: all. */
    QOSA_BLE_ADV_FILTER_SCAN_ANY_CON_WLST    = 0x02,  /**< Scan requests: all; Conn requests: WL only. */
    QOSA_BLE_ADV_FILTER_SCAN_WLST_CON_WLST   = 0x03,  /**< Scan & conn requests: WL only. */
} qosa_ble_adv_filter_policy_e;

/**
 * @brief GAP Advertising Channel Map — 广播信道位掩码.
 *
 * Bit field selecting which advertising channels to use.
 * Values match BTDM @ref gap_adv_chan.
 */
typedef enum {
    QOSA_BLE_ADV_CHAN_NONE = 0, /**< Unspecified; qosa_ble_adv_t uses all advertising channels. */
    QOSA_BLE_ADV_CHAN_37  = 0x01,  /**< Channel 37 (2402 MHz). */
    QOSA_BLE_ADV_CHAN_38  = 0x02,  /**< Channel 38 (2426 MHz). */
    QOSA_BLE_ADV_CHAN_39  = 0x04,  /**< Channel 39 (2480 MHz). */
    QOSA_BLE_ADV_CHAN_ALL = 0x07,  /**< All three advertising channels. */
} qosa_ble_adv_chan_map_e;

/**
 * @brief BLE PHY type — 物理层速率选择.
 *
 * 与 @ref gapm_phy_type 数值对齐.
 * - LE 1M: 强制支持，用于广播/扫描主信道.
 * - LE 2M: 不能用于广播/扫描主信道（仅连接与 Secondary Advertising 可用）.
 * - LE Coded: 长距离模式.
 */
typedef enum {
    QOSA_BLE_PHY_NONE = 0, /**< Unspecified; allowed only where a field documents a default. */
    QOSA_BLE_PHY_LE_1M   = 1,  /**< LE 1M PHY（默认） */
    QOSA_BLE_PHY_LE_2M   = 2,  /**< LE 2M PHY（Secondary Adv / Connection） */
    QOSA_BLE_PHY_LE_CODED = 3, /**< LE Coded PHY（长距离） */
} qosa_ble_phy_e;

/**
 * @brief Periodic Advertising Synchronization Type — 周期广播同步方式.
 *
 * Mirrors BTDM @ref gap_per_sync_type values.
 */
typedef enum {
    QOSA_BLE_PER_SYNC_TYPE_GEN  = 0,  /**< General sync — use advertiser info from scan report. */
    QOSA_BLE_PER_SYNC_TYPE_SEL  = 1,  /**< Selective sync — use Periodic Advertiser List. */
    QOSA_BLE_PER_SYNC_TYPE_PAST = 2,  /**< PAST — sync info transferred over existing connection. */
} qosa_ble_per_sync_type_e;

/**
 * @brief SMP Key Distribution Flags — 配对键分发选择.
 *
 * Controls which keys are distributed during the pairing/bonding process.
 * Values match BTDM @ref gap_sec_key_distribution_sel; combine with bitwise OR.
 */
typedef enum {
    QOSA_BLE_KEY_DIST_NONE = 0, /**< No explicit key distribution flags; see the parameter default. */
    QOSA_BLE_KEY_DIST_IRK  = 0x02,  /**< Distribute IRK (Identity Resolving Key) for RPA resolution. */
    QOSA_BLE_KEY_DIST_CSRK = 0x04,  /**< Distribute CSRK (Connection Signature Resolving Key). */
} qosa_ble_key_dist_e;

/*===========================================================================
 * Error Codes
 *==========================================================================*/

/** @brief BLE error code base, same pattern as QOSA_ERRCODE_OS_BASE in qosa_sys.h */
#define QOSA_ERRCODE_BLE_BASE (QOSA_COMPONENT_API_BLE << 16)

/** @brief Cross-platform abstraction alias for the BLE error code base. */
#define QOSA_BLE_ERRCODE_BASE  QOSA_ERRCODE_BLE_BASE

/**
 * @brief BLE operation error codes.
 *
 * Error-returning API functions return a value of this type.  @ref QOSA_BLE_SUCCESS
 * indicates that the call parameters were valid and the synchronous part of
 * the operation has been accepted; asynchronous completion is reported via
 * @ref qosa_ble_cb_t events.
 */
typedef enum {
    QOSA_BLE_SUCCESS              = 0,                                    /**< Operation succeeded. */
    QOSA_BLE_EXECUTE_ERR          = 1  | QOSA_ERRCODE_BLE_BASE,          /**< Generic execution failure. */
    QOSA_BLE_MEM_ADDR_NULL_ERR    = 2  | QOSA_ERRCODE_BLE_BASE,          /**< Required pointer argument is NULL. */
    QOSA_BLE_OPEN_REPEAT_ERR      = 3  | QOSA_ERRCODE_BLE_BASE,          /**< BLE stack is already open. */
    QOSA_BLE_NOT_OPEN_ERR         = 4  | QOSA_ERRCODE_BLE_BASE,          /**< BLE stack has not been opened yet. */
    QOSA_BLE_INVALID_PARAM_ERR    = 5  | QOSA_ERRCODE_BLE_BASE,          /**< One or more parameters are invalid. */
    QOSA_BLE_BUSY_ERR             = 6  | QOSA_ERRCODE_BLE_BASE,          /**< A conflicting operation is in progress. */
    QOSA_BLE_NO_RESOURCE_ERR      = 7  | QOSA_ERRCODE_BLE_BASE,          /**< Insufficient memory / handles / controller resources. */
    QOSA_BLE_NOT_CONNECTED_ERR    = 8  | QOSA_ERRCODE_BLE_BASE,          /**< Operation requires an active connection. */
    QOSA_BLE_NOT_SUPPORT_ERR      = 9  | QOSA_ERRCODE_BLE_BASE,          /**< The current platform does not support this API, feature, or valid parameter selection. */
    QOSA_BLE_SEC_ERR              = 10 | QOSA_ERRCODE_BLE_BASE,          /**< Security or pairing operation failed. */
    QOSA_BLE_TIMEOUT_ERR          = 11 | QOSA_ERRCODE_BLE_BASE,          /**< Operation timed out. */
} qosa_ble_error_e;

/*===========================================================================
 * Opaque Handles
 *==========================================================================*/

/**
 * @brief Opaque BLE connection handle.
 *
 * Obtained from @ref QOSA_BLE_EVT_CONN; used with all connection-scoped
 * APIs (disconnect, MTU, GATT, security).  Applications must not
 * dereference or construct this pointer.
 */
typedef void *qosa_ble_conn_t;

/**
 * @brief Application-defined local GATT attribute ID.
 *
 * Stable identifier used in the local GATT database and in GATTS read/write
 * events.  It is NOT an ATT protocol handle.
 */
typedef qosa_uint16_t qosa_ble_attr_id_t;

/**
 * @brief Opaque BLE advertising set handle.
 *
 * Returned by @ref qosa_ble_gap_adv_set(); used with @ref qosa_ble_gap_adv_start(),
 * @ref qosa_ble_gap_adv_stop(), @ref qosa_ble_gap_per_adv_data_set(), and
 * @ref qosa_ble_gap_adv_delete().  Applications must not dereference or
 * construct this pointer.  Use @ref QOSA_BLE_INVALID_ADV_HANDLE as the
 * sentinel.
 */
typedef void *qosa_ble_adv_handle_t;

/*===========================================================================
 * Data Buffer
 *==========================================================================*/

/**
 * @brief Generic BLE data buffer (byte array + length).
 *
 * Used for advertising data and GATT values.
 * When received in an event callback the pointed-to data is valid only
 * for the duration of the callback; the application must copy it if
 * longer retention is needed.
 */
typedef struct {
    qosa_uint8_t *data;   /**< Pointer to the data bytes. */
    qosa_uint16_t len;    /**< Number of valid bytes in @p data. */
} qosa_ble_data_t;

/*===========================================================================
 * Address
 *==========================================================================*/

/**
 * @brief BLE device address type, shared by local and peer addresses.
 *
 * Public and Static Random are distinct selections. Values are QOSA address
 * classifications, not native controller Own_Address_Type encodings; adapters
 * must translate them explicitly. Zero always means Public, not a default
 * Static Random address.
 */
typedef enum {
    QOSA_BLE_ADDR_PUBLIC        = 0,  /**< Public device address (IEEE-assigned, per Bluetooth Core Spec). */
    QOSA_BLE_ADDR_RANDOM_STATIC = 1,  /**< Static random device address (may change on power cycle). */
    QOSA_BLE_ADDR_RANDOM_PRIVATE = 2, /**< Private random device address (resolvable or non-resolvable, controller/Host managed). */
} qosa_ble_addr_type_e;

/**
 * @brief BLE device address (6-byte value + type).
 */
typedef struct {
    qosa_uint8_t        value[QOSA_BLE_ADDR_LEN]; /**< 6-byte address in display order (MSB first, e.g. AA:BB:CC:DD:EE:FF). */
    qosa_ble_addr_type_e type;                     /**< Address type classification. */
} qosa_ble_addr_t;
/**
 * @brief Periodic Advertiser List (PAL) entry for @ref qosa_ble_gap_per_adv_list_add().
 */
typedef struct {
    qosa_ble_addr_t addr;    /**< Advertiser identity address. */
    qosa_uint8_t    adv_sid; /**< Advertising SID (0x00-0x0F). */
} qosa_ble_pal_entry_t;

/**
 * @brief Resolving Address List (RAL) entry for @ref qosa_ble_gap_ral_add().
 */
typedef struct {
    qosa_ble_addr_t addr;        /**< Peer identity address. */
    qosa_uint8_t    peer_irk[16];/**< Peer IRK (128-bit). */
} qosa_ble_ral_entry_t;

/**
 * @brief Advertising set state — returned by @ref qosa_ble_gap_adv_get_state().
 */
typedef enum {
    QOSA_BLE_ADV_STATE_NONE      = 0,
    QOSA_BLE_ADV_STATE_IDLE      = 1,
    QOSA_BLE_ADV_STATE_CREATING  = 2,
    QOSA_BLE_ADV_STATE_STARTING  = 3,
    QOSA_BLE_ADV_STATE_WORKING   = 4,
    QOSA_BLE_ADV_STATE_STOPPING  = 5,
    QOSA_BLE_ADV_STATE_DELETING  = 6,
} qosa_ble_adv_state_e;


/*===========================================================================
 * UUID
 *==========================================================================*/

/**
 * @brief BLE UUID length constants — values match BTDM UUID_SIZE_* for
 *        direct memory-layout compatibility with @ref gatt_uuid_t.
 */
#define QOSA_BLE_UUID_SIZE_NONE  0   /**< No UUID present. */
#define QOSA_BLE_UUID_SIZE_16    2   /**< 16-bit UUID (Bluetooth SIG assigned). */
#define QOSA_BLE_UUID_SIZE_32    4   /**< 32-bit UUID. */
#define QOSA_BLE_UUID_SIZE_128   16  /**< 128-bit UUID (vendor-specific). */

/**
 * @brief BLE UUID value — layout matches @ref gatt_uuid_t (BTDM),
 *        enabling direct struct copy in the platform adapter.
 *
 * The @p value buffer always holds 16 bytes; only the first @p size bytes
 * are meaningful.  Bytes are stored in Bluetooth little-endian order.
 */
typedef struct {
    qosa_uint8_t         size;         /**< UUID byte length: @ref QOSA_BLE_UUID_SIZE_16 (2), QOSA_BLE_UUID_SIZE_32 (4), or QOSA_BLE_UUID_SIZE_128 (16). */
    qosa_uint8_t         value[QOSA_BLE_UUID_128_LEN]; /**< UUID byte array (little-endian). */
} qosa_ble_uuid_t;

/*===========================================================================
 * GATT Attribute type classification
 *==========================================================================*/

/**
 * @brief GATT attribute type classification.
 */
typedef enum {
    QOSA_BLE_ATTR_SERVICE = 0,  /**< Primary service declaration. */
    QOSA_BLE_ATTR_CHAR_DECL = 1, /**< Characteristic declaration (UUID 0x2803). Must precede each QOSA_BLE_ATTR_CHAR entry. */
    QOSA_BLE_ATTR_CHAR    = 2,  /**< Characteristic value. */
    QOSA_BLE_ATTR_DESC    = 3,  /**< Descriptor (e.g. CCCD). */
} qosa_ble_attr_type_e;

/**
 * @brief GATT attribute property flags — match BTDM GATT_PROP_* values
 *        for direct memory-layout compatibility.
 *
 * These are used in the @ref qosa_ble_attr_t::prop field.
 */
#define QOSA_BLE_GATT_PROP_READ        (1U << 1)  /**< Attribute is Readable. */
#define QOSA_BLE_GATT_PROP_WRITE_CMD   (1U << 2)  /**< Write with no response. */
#define QOSA_BLE_GATT_PROP_WRITE_REQ   (1U << 3)  /**< Write request. */
#define QOSA_BLE_GATT_PROP_NOTI        (1U << 4)  /**< Notification. */
#define QOSA_BLE_GATT_PROP_INDI        (1U << 5)  /**< Indication. */

/**
 * @brief GATT attribute access-permission flags — match BTDM GATT_PROP_*
 *        upper bits for direct memory-layout compatibility.
 *
 * These occupy the upper bits of the same @ref qosa_ble_attr_t::prop field
 * as the property flags above; permissions are NOT a separate struct field.
 * Combine them with the property flags using bitwise OR, e.g.
 * @code prop = QOSA_BLE_GATT_PROP_READ | QOSA_BLE_GATT_PERM_READ_AUTH; @endcode
 */
#define QOSA_BLE_GATT_PERM_READ_UNAUTH   (1U << 8)   /**< Read requires an unauthenticated (Just Works) link. */
#define QOSA_BLE_GATT_PERM_READ_AUTH     (2U << 8)   /**< Read requires an authenticated link (passkey / OOB). */
#define QOSA_BLE_GATT_PERM_READ_SEC_CONN (3U << 8)   /**< Read requires an LE Secure Connections link. */
#define QOSA_BLE_GATT_PERM_WRITE_UNAUTH  (1U << 10)  /**< Write requires an unauthenticated link. */
#define QOSA_BLE_GATT_PERM_WRITE_AUTH    (2U << 10)  /**< Write requires an authenticated link. */
#define QOSA_BLE_GATT_PERM_WRITE_SEC_CONN (3U << 10) /**< Write requires an LE Secure Connections link. */
#define QOSA_BLE_GATT_PERM_NI_UNAUTH     (1U << 12)  /**< Notify/Indicate requires an unauthenticated link. */
#define QOSA_BLE_GATT_PERM_NI_AUTH       (2U << 12)  /**< Notify/Indicate requires an authenticated link. */
#define QOSA_BLE_GATT_PERM_NI_SEC_CONN   (3U << 12)  /**< Notify/Indicate requires an LE Secure Connections link. */
#define QOSA_BLE_GATT_PERM_READ_AUTHOR   (1U << 14)  /**< Read requires authorization (application decides). */
#define QOSA_BLE_GATT_PERM_WRITE_AUTHOR  (2U << 14)  /**< Write requires authorization (application decides). */

/**
 * @brief Single local GATT Server attribute.
 *
 * The first four fields (uuid / prop / max_size / p_data) have the same
 * memory layout as BTDM's @ref gatt_attribute_t, enabling direct struct
 * copy in the platform adapter.
 *
 * The @p id and @p type fields are qosa-specific and used for event routing.
 *
 * Use @ref QOSA_BLE_GATT_PROP_READ, QOSA_BLE_GATT_PROP_NOTI, etc. for @p prop.
 */
typedef struct {
    /* <<<< memory layout matches gatt_attribute_t >>>> */
    qosa_ble_uuid_t       uuid;       /**< Attribute UUID. */
    qosa_uint16_t         prop;       /**< Attribute properties (GATT_PROP_* bitmask). */
    qosa_uint16_t         max_size;   /**< Maximum value length in bytes. */
    qosa_uint8_t         *p_data;     /**< Pointer to the initial value buffer; NULL means dynamic (handled in GATTS events). */

    /* <<<< qosa-specific fields >>>> */
    qosa_ble_attr_id_t    id;         /**< Application-defined stable attribute ID. */
    qosa_ble_attr_type_e  type;       /**< Attribute classification. */
} qosa_ble_attr_t;

/**
 * @brief Complete local GATT Server database descriptor.
 *
 * Passed to @ref qosa_ble_gatts_set().  The @p attrs array
 * should have static lifetime; the stack does not copy it.
 */
typedef struct {
    const qosa_ble_attr_t *attrs;  /**< Pointer to ordered attribute array. */
    qosa_uint16_t          count;  /**< Number of entries in @p attrs. */
} qosa_ble_db_t;

/*===========================================================================
 * Event IDs
 *==========================================================================*/

/** @brief Base value for BLE event identifiers. */
#define QOSA_BLE_EVT_BASE             (0x0U)

/**
 * @brief BLE event identifiers (explicit integer values based on QOSA_BLE_EVT_BASE).
 *
 * Existing event values are stable; offsets 32–39 are reserved. Each event
 * documents its data union member, or explicitly indicates status-only data.
 */
typedef enum {
    QOSA_BLE_EVT_NONE = 0, /**< No event; never delivered to the application. */
    /* ---- Advertising ---- */
    QOSA_BLE_EVT_ADV_START              = QOSA_BLE_EVT_BASE + 1, /**< @ref qosa_ble_adv_evt_t (@c data.adv); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_ADV_STOP               = QOSA_BLE_EVT_BASE + 2, /**< @ref qosa_ble_adv_evt_t (@c data.adv); result in @ref qosa_ble_evt_t::status. */

    /* ---- Scanning ---- */
    QOSA_BLE_EVT_SCAN_START             = QOSA_BLE_EVT_BASE + 3, /**< Status only: @ref qosa_ble_evt_t::status; no data payload. */
    QOSA_BLE_EVT_SCAN_STOP              = QOSA_BLE_EVT_BASE + 4, /**< Status only: @ref qosa_ble_evt_t::status; no data payload. */
    QOSA_BLE_EVT_SCAN_REPORT            = QOSA_BLE_EVT_BASE + 5, /**< @ref qosa_ble_scan_report_t (@c data.scan); result in @ref qosa_ble_evt_t::status. */

    /* ---- Connection ---- */
    QOSA_BLE_EVT_CONN                   = QOSA_BLE_EVT_BASE + 6, /**< @ref qosa_ble_conn_info_t (@c data.conn); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_DISC                   = QOSA_BLE_EVT_BASE + 7, /**< @ref qosa_ble_disc_t (@c data.disc); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_MTU                    = QOSA_BLE_EVT_BASE + 8, /**< @ref qosa_ble_mtu_upd_t (@c data.mtu); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_PARAM                  = QOSA_BLE_EVT_BASE + 9, /**< @ref qosa_ble_param_upd_t (@c data.param); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_CONNECTING             = QOSA_BLE_EVT_BASE + 10, /**< Status only: @ref qosa_ble_evt_t::status; no data payload. */
    QOSA_BLE_EVT_CONNECTION_FAILED      = QOSA_BLE_EVT_BASE + 11, /**< Status only: @ref qosa_ble_evt_t::status; no data payload. */
    QOSA_BLE_EVT_PARAM_REJECT           = QOSA_BLE_EVT_BASE + 12, /**< @ref qosa_ble_param_upd_t (@c data.param); result in @ref qosa_ble_evt_t::status. */

    /* ---- Security ---- */
    QOSA_BLE_EVT_SECURITY               = QOSA_BLE_EVT_BASE + 13, /**< @ref qosa_ble_sec_t (@c data.sec); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_OOB_DATA               = QOSA_BLE_EVT_BASE + 14, /**< @ref qosa_ble_sec_oob_data_t (@c data.oob_data); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_PAIRING_CANCEL         = QOSA_BLE_EVT_BASE + 15, /**< @ref qosa_ble_conn_evt_t (@c data.conn_evt); result in @ref qosa_ble_evt_t::status. */

    /* ---- GATT Server ---- */
    QOSA_BLE_EVT_GATTS_READ             = QOSA_BLE_EVT_BASE + 16, /**< @ref qosa_ble_read_req_t (@c data.read_req); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_GATTS_WRITE            = QOSA_BLE_EVT_BASE + 17, /**< @ref qosa_ble_write_req_t (@c data.write_req); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_GATTS_SENT             = QOSA_BLE_EVT_BASE + 18, /**< @ref qosa_ble_send_t (@c data.sent); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_GATTS_ATT_INFO         = QOSA_BLE_EVT_BASE + 19, /**< @ref qosa_ble_att_info_evt_t (@c data.att_info); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_SVC_CHANGED            = QOSA_BLE_EVT_BASE + 20, /**< @ref qosa_ble_conn_evt_t (@c data.conn_evt); result in @ref qosa_ble_evt_t::status. */

    /* ---- GATT Client ---- */
    QOSA_BLE_EVT_GATTC_DISCOVER         = QOSA_BLE_EVT_BASE + 21, /**< @ref qosa_ble_conn_evt_t (@c data.conn_evt); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_GATTC_READ             = QOSA_BLE_EVT_BASE + 22, /**< @ref qosa_ble_gattc_read_info_t (@c data.gattc_read); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_GATTC_WRITE            = QOSA_BLE_EVT_BASE + 23, /**< @ref qosa_ble_gattc_write_info_t (@c data.gattc_write); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_GATTC_NOTIFY           = QOSA_BLE_EVT_BASE + 24, /**< @ref qosa_ble_gattc_notify_info_t (@c data.gattc_notify); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_GATTC_INDICATE         = QOSA_BLE_EVT_BASE + 25, /**< @ref qosa_ble_gattc_notify_info_t (@c data.gattc_notify); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_GATTC_SVC_DISC         = QOSA_BLE_EVT_BASE + 26, /**< @ref qosa_ble_gattc_svc_info_t (@c data.gattc_svc); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_GATTC_CHAR_DISC        = QOSA_BLE_EVT_BASE + 27, /**< @ref qosa_ble_gattc_char_info_t (@c data.gattc_char); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_GATTC_DESC_DISC        = QOSA_BLE_EVT_BASE + 28, /**< @ref qosa_ble_gattc_desc_info_t (@c data.gattc_desc); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_GATTC_READ_UUID        = QOSA_BLE_EVT_BASE + 29, /**< @ref qosa_ble_gattc_read_info_t (@c data.gattc_read); result in @ref qosa_ble_evt_t::status. */

    /* ---- GATT Link ---- */
    QOSA_BLE_EVT_GATT_LINK_CREATE       = QOSA_BLE_EVT_BASE + 30, /**< @ref qosa_ble_conn_evt_t (@c data.conn_evt); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_GATT_LINK_LOST         = QOSA_BLE_EVT_BASE + 31, /**< @ref qosa_ble_conn_evt_t (@c data.conn_evt); result in @ref qosa_ble_evt_t::status. */

    /* ---- GAP ---- */
    QOSA_BLE_EVT_PEER_NAME              = QOSA_BLE_EVT_BASE + 40, /**< @ref qosa_ble_peer_name_t (@c data.peer_name); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_PEER_APPEARANCE        = QOSA_BLE_EVT_BASE + 41, /**< @ref qosa_ble_peer_appearance_t (@c data.peer_appearance); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_SLAVE_PREF_PARAM       = QOSA_BLE_EVT_BASE + 42, /**< @ref qosa_ble_conn_evt_t (@c data.conn_evt); result in @ref qosa_ble_evt_t::status. */

    /* ---- Periodic Advertising Sync ---- */
    QOSA_BLE_EVT_PER_SYNC_START         = QOSA_BLE_EVT_BASE + 43, /**< Status only: @ref qosa_ble_evt_t::status; no data payload. */
    QOSA_BLE_EVT_PER_SYNC_END           = QOSA_BLE_EVT_BASE + 44, /**< Status only: @ref qosa_ble_evt_t::status; no data payload. */
    QOSA_BLE_EVT_PER_SYNC_ESTABLISHED   = QOSA_BLE_EVT_BASE + 45, /**< @ref qosa_ble_per_sync_established_t (@c data.per_sync); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_PER_SYNC_CTRL_CMP      = QOSA_BLE_EVT_BASE + 46, /**< Status only: @ref qosa_ble_evt_t::status; no data payload. */
    QOSA_BLE_EVT_PER_ADV_SYNC_TRANS_CMP = QOSA_BLE_EVT_BASE + 47, /**< @ref qosa_ble_conn_evt_t (@c data.conn_evt); result in @ref qosa_ble_evt_t::status. */

    /* ---- Periodic Advertising List ---- */
    QOSA_BLE_EVT_PER_ADV_LIST_ADDED     = QOSA_BLE_EVT_BASE + 48, /**< Status only: @ref qosa_ble_evt_t::status; no data payload. */
    QOSA_BLE_EVT_PER_ADV_LIST_REMOVED   = QOSA_BLE_EVT_BASE + 49, /**< Status only: @ref qosa_ble_evt_t::status; no data payload. */
    QOSA_BLE_EVT_PER_ADV_LIST_CLEARED   = QOSA_BLE_EVT_BASE + 50, /**< Status only: @ref qosa_ble_evt_t::status; no data payload. */

    /* ---- Link Control ---- */
    QOSA_BLE_EVT_LINK_VERSION           = QOSA_BLE_EVT_BASE + 51, /**< @ref qosa_ble_link_ver_t (@c data.link_ver); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_LINK_FEATURE           = QOSA_BLE_EVT_BASE + 52, /**< @ref qosa_ble_link_feat_t (@c data.link_feat); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_PKT_SIZE               = QOSA_BLE_EVT_BASE + 53, /**< @ref qosa_ble_pkt_size_t (@c data.pkt_size); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_CH_MAP                 = QOSA_BLE_EVT_BASE + 54, /**< @ref qosa_ble_ch_map_t (@c data.ch_map); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_PHY_UPDATE             = QOSA_BLE_EVT_BASE + 55, /**< @ref qosa_ble_phy_t (@c data.phy); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_PHY_REJECT             = QOSA_BLE_EVT_BASE + 56, /**< @ref qosa_ble_phy_reject_t (@c data.phy_reject); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_RSSI                   = QOSA_BLE_EVT_BASE + 57, /**< @ref qosa_ble_rssi_t (@c data.rssi); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_LINK_ACTIVE_INFO       = QOSA_BLE_EVT_BASE + 58, /**< @ref qosa_ble_link_active_info_t (@c data.link_info); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_PKT_SIZE_EXCHANGE      = QOSA_BLE_EVT_BASE + 59, /**< @ref qosa_ble_pkt_size_t (@c data.pkt_size); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_LINK_FEATURE_REQ       = QOSA_BLE_EVT_BASE + 60, /**< @ref qosa_ble_link_feat_t (@c data.link_feat); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_LINK_VERSION_REQ       = QOSA_BLE_EVT_BASE + 61, /**< @ref qosa_ble_link_ver_t (@c data.link_ver); result in @ref qosa_ble_evt_t::status. */
    QOSA_BLE_EVT_CONN_PHY_QUERY         = QOSA_BLE_EVT_BASE + 62, /**< @ref qosa_ble_phy_t (@c data.phy); result in @ref qosa_ble_evt_t::status. */

    /* ---- RF Factory Test ---- */
    QOSA_BLE_EVT_RF_TEST_TX_TIMEOUT     = QOSA_BLE_EVT_BASE + 63, /**< Status only: @ref qosa_ble_evt_t::status; no data payload. */
    QOSA_BLE_EVT_RF_TEST_RX_TIMEOUT     = QOSA_BLE_EVT_BASE + 64, /**< @ref qosa_ble_rf_test_rx_result_t (@c data.rf_test_rx); result in @ref qosa_ble_evt_t::status. */
} qosa_ble_evt_id_e;

/*===========================================================================
 * RSSI Read Mode
 *==========================================================================*/

/**
 * @brief RSSI read mode — synchronous (blocking) or asynchronous (fire-and-forget).
 *
 * - @ref QOSA_BLE_RSSI_MODE_SYNC  : caller blocks until result arrives or timeout
 * - @ref QOSA_BLE_RSSI_MODE_ASYNC : caller returns immediately; result via
 *                                    @ref QOSA_BLE_EVT_RSSI event
 *
 * @warning SYNC mode MUST NOT be used from within the BLE event callback
 *          (ble_evt_cb) — doing so will deadlock the BTDM event processing loop.
 */
typedef enum {
    QOSA_BLE_RSSI_MODE_ASYNC = 0, /**< Fire-and-forget, result via QOSA_BLE_EVT_RSSI. */
    QOSA_BLE_RSSI_MODE_SYNC  = 1, /**< Blocking read, result via out_rssi. */
} qosa_ble_rssi_mode_e;
/**
 * @brief Generic sync/async operation mode — shared by scan control, disconnect,
 *        MTU exchange, security pairing, advertising start/stop, and GATT reads.
 *
 * - @ref QOSA_BLE_OP_MODE_ASYNC : fire-and-forget; result arrives via event callback.
 * - @ref QOSA_BLE_OP_MODE_SYNC  : caller blocks until the operation completes or
 *                                 2000 ms timeout expires.
 *
 * @warning SYNC mode MUST NOT be used from within the BLE event callback
 *          (ble_evt_cb) — doing so will deadlock the BTDM event processing loop.
 *
 * ASYNC=0 is the default (backward-compatible zero-init).
 */
typedef enum {
    QOSA_BLE_OP_MODE_ASYNC = 0, /**< Fire-and-forget (default). */
    QOSA_BLE_OP_MODE_SYNC  = 1, /**< Blocking wait-for-result. */
} qosa_ble_op_mode_e;

/** @brief Scan operation mode (start/stop). */
typedef qosa_ble_op_mode_e qosa_ble_scan_op_mode_e;

/** @brief Disconnect operation mode. */
typedef qosa_ble_op_mode_e qosa_ble_disc_mode_e;

/** @brief MTU exchange operation mode. */
typedef qosa_ble_op_mode_e qosa_ble_mtu_mode_e;

/** @brief Security pairing operation mode. */
typedef qosa_ble_op_mode_e qosa_ble_sec_pair_mode_e;

/** @brief GATT Client read operation mode (read / read_by_uuid / read_multiple). */
typedef qosa_ble_op_mode_e qosa_ble_gattc_read_mode_e;

/** @brief Advertising start/stop operation mode. */
typedef qosa_ble_op_mode_e qosa_ble_adv_op_mode_e;

/** @brief Connection initiation operation mode. */
typedef qosa_ble_op_mode_e qosa_ble_connect_mode_e;
typedef qosa_ble_op_mode_e qosa_ble_link_feat_mode_e;        /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking). */
typedef qosa_ble_op_mode_e qosa_ble_link_ver_mode_e;         /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking). */
typedef qosa_ble_op_mode_e qosa_ble_phy_query_mode_e;        /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking). */
typedef qosa_ble_op_mode_e qosa_ble_pse_mode_e;              /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking). */

/*===========================================================================
 * RF Test (BLE/BT Factory Test) Enums
 *==========================================================================*/

typedef enum {
    QOSA_BLE_RF_TEST_PHY_BLE_1M = 0,
    QOSA_BLE_RF_TEST_PHY_BLE_2M = 1,
    QOSA_BLE_RF_TEST_PHY_BT     = 2,
} qosa_ble_rf_test_phy_e;

typedef enum {
    QOSA_BLE_RF_TEST_PAYLOAD_CW       = 0,
    QOSA_BLE_RF_TEST_PAYLOAD_PRBS9    = 1,
    QOSA_BLE_RF_TEST_PAYLOAD_00001111 = 2,
    QOSA_BLE_RF_TEST_PAYLOAD_11110000 = 3,
    QOSA_BLE_RF_TEST_PAYLOAD_ALL_0    = 4,
    QOSA_BLE_RF_TEST_PAYLOAD_ALL_1    = 5,
} qosa_ble_rf_test_payload_e;

typedef enum {
    QOSA_BLE_RF_TEST_BT_PKT_DH1  = 0,
    QOSA_BLE_RF_TEST_BT_PKT_DH3  = 1,
    QOSA_BLE_RF_TEST_BT_PKT_DH5  = 2,
    QOSA_BLE_RF_TEST_BT_PKT_2DH1 = 3,
    QOSA_BLE_RF_TEST_BT_PKT_2DH3 = 4,
    QOSA_BLE_RF_TEST_BT_PKT_2DH5 = 5,
    QOSA_BLE_RF_TEST_BT_PKT_3DH1 = 6,
    QOSA_BLE_RF_TEST_BT_PKT_3DH3 = 7,
    QOSA_BLE_RF_TEST_BT_PKT_3DH5 = 8,
} qosa_ble_rf_test_bt_pkt_type_e;

typedef enum {
    QOSA_BLE_RF_TEST_CW_OFFSET_100K  = 0,
    QOSA_BLE_RF_TEST_CW_OFFSET_250K  = 1,
    QOSA_BLE_RF_TEST_CW_OFFSET_500K  = 2,
    QOSA_BLE_RF_TEST_CW_OFFSET_800K  = 3,
    QOSA_BLE_RF_TEST_CW_OFFSET_1000K = 4,
    QOSA_BLE_RF_TEST_CW_OFFSET_1300K = 5,
    QOSA_BLE_RF_TEST_CW_OFFSET_2000K = 6,
    QOSA_BLE_RF_TEST_CW_OFFSET_NONE  = 16,
} qosa_ble_rf_test_cw_offset_e;

typedef enum {
    QOSA_BLE_RF_TEST_MOD_IDX_STANDARD = 0,
    QOSA_BLE_RF_TEST_MOD_IDX_STABLE   = 1,
} qosa_ble_rf_test_mod_idx_e;

typedef enum {
    QOSA_BLE_RF_TEST_STATE_IDLE = 0,
    QOSA_BLE_RF_TEST_STATE_TX   = 1,
    QOSA_BLE_RF_TEST_STATE_RX   = 2,
} qosa_ble_rf_test_state_e;

/**
 * @brief Parameters for @ref qosa_ble_gap_read_rssi.
 *
 * @note For ASYNC mode, call @p out_rssi with QOSA_NULL —
 *       the result arrives as a @ref QOSA_BLE_EVT_RSSI event.
 */
typedef struct {
    qosa_ble_conn_t      conn; /**< Connection handle. */
    qosa_ble_rssi_mode_e mode; /**< Sync (blocking) or async (fire-and-forget). */
} qosa_ble_read_rssi_param_t;

/*===========================================================================
 * Connection Role
 *==========================================================================*/

/**
 * @brief Local device role within a BLE connection.
 */
typedef enum {
    QOSA_BLE_CONN_PERIPH  = 0,  /**< This device is the Peripheral (slave). */
    QOSA_BLE_CONN_CENTRAL = 1,  /**< This device is the Central (master). */
} qosa_ble_conn_role_e;

/**
 * @brief Periodic Advertising Synchronization Established — delivered in
 *        @ref QOSA_BLE_EVT_PER_SYNC_ESTABLISHED.
 */
typedef struct {
    qosa_ble_addr_t addr;     /**< Synchronized advertiser address. */
    qosa_uint8_t    phy;      /**< PHY on which sync was established (1=1M, 2=2M, 3=Coded). */
    qosa_uint16_t   intv;     /**< Periodic advertising interval (1.25 ms units). */
    qosa_uint8_t    adv_sid;  /**< Advertising SID. */
    qosa_uint16_t   serv_data;/**< Service data (valid only for PAST; 0 otherwise). */
} qosa_ble_per_sync_established_t;

/**
 * @brief Bond Information — returned by @ref qosa_ble_gap_get_bond_info().
 *
 * Contains peer identity and security material for a bonded device.
 */
typedef struct {
    qosa_uint8_t    conidx;      /**< Connection index (0xFF if not connected). */
    qosa_uint8_t    status;      /**< Pairing result status; 0 = success. */
    qosa_bool_t     bonded;      /**< QOSA_TRUE if bond information exists for this device. */
    qosa_bool_t     encrypted;   /**< QOSA_TRUE if the link is currently encrypted (only valid when connected). */
    qosa_ble_addr_t peer_addr;   /**< Peer device address. */
    qosa_ble_addr_t peer_id_addr;/**< Peer identity address (may differ from peer_addr for RPA). */
    qosa_uint8_t    peer_irk[16];/**< Peer IRK (Identity Resolving Key). */
    struct {
        qosa_uint8_t  ltk[16];   /**< Long Term Key. */
        qosa_uint16_t ediv;      /**< Encryption Diversifier. */
        qosa_uint8_t  randnb[8]; /**< Random Number. */
        qosa_uint8_t  key_size;  /**< Encryption key size (7-16). */
    } peer_ltk;                   /**< Peer LTK for encryption. */
} qosa_ble_bond_info_t;

/** @brief Bond lookup key for @ref qosa_ble_gap_get_bond_info(). */
typedef enum {
    QOSA_BLE_BOND_BY_INDEX = 0,  /**< Look up by bond-list index.         */
    QOSA_BLE_BOND_BY_CONN  = 1,  /**< Look up by active connection handle (fills bonded/encrypted). */
} qosa_ble_bond_by_e;

/** @brief Unified bond query descriptor. */
typedef struct {
    qosa_ble_bond_by_e  by;      /**< Lookup key type. */
    union {
        qosa_uint8_t    index;   /**< Bond-list index (BY_INDEX). */
        qosa_ble_conn_t conn;    /**< Connection handle (BY_CONN). */
    } key;
} qosa_ble_bond_query_t;

/*===========================================================================
 * Event Data Structures
 *==========================================================================*/

/**
 * @brief Connection info delivered in @ref QOSA_BLE_EVT_CONN.
 */
typedef struct {
    qosa_ble_conn_t      conn;      /**< Opaque connection handle (valid for lifetime of connection). */
    qosa_ble_conn_role_e role;      /**< Local role in this connection. */
    qosa_ble_addr_t      peer_addr; /**< Peer device address (MAC). */
} qosa_ble_conn_info_t;

/**
 * @brief Connection context for link, discovery, security cancellation and
 *        preferred-parameter request events; result is in qosa_ble_evt_t::status.
 */
typedef struct {
    qosa_ble_conn_t conn; /**< Affected connection. */
} qosa_ble_conn_evt_t;

/** @brief Peer device name delivered in @ref QOSA_BLE_EVT_PEER_NAME. */
typedef struct {
    qosa_ble_conn_t conn; /**< Peer connection. */
    qosa_ble_data_t name; /**< Name bytes, not necessarily NUL-terminated; callback-scoped. */
} qosa_ble_peer_name_t;

/** @brief Peer appearance delivered in @ref QOSA_BLE_EVT_PEER_APPEARANCE. */
typedef struct {
    qosa_ble_conn_t conn;       /**< Peer connection. */
    qosa_uint16_t appearance;  /**< GAP appearance value. */
} qosa_ble_peer_appearance_t;

/** @brief Attribute context delivered in @ref QOSA_BLE_EVT_GATTS_ATT_INFO. */
typedef struct {
    qosa_ble_conn_t conn;       /**< Peer connection. */
    qosa_ble_attr_id_t attr_id; /**< Local attribute ID. */
} qosa_ble_att_info_evt_t;

/**
 * @brief Disconnection info delivered in @ref QOSA_BLE_EVT_DISC.
 *
 * After the callback returns the @p conn handle is invalidated.
 */
typedef struct {
    qosa_ble_conn_t conn;   /**< Connection that was disconnected. */
    qosa_uint8_t    reason; /**< Controller-reported disconnect reason code. */
} qosa_ble_disc_t;

/**
 * @brief ATT MTU update delivered in @ref QOSA_BLE_EVT_MTU.
 */
typedef struct {
    qosa_ble_conn_t conn;  /**< Connection on which MTU changed. */
    qosa_uint16_t   mtu;   /**< New ATT MTU value. */
} qosa_ble_mtu_upd_t;

/**
 * @brief Connection parameter update delivered in @ref QOSA_BLE_EVT_PARAM.
 */
typedef struct {
    qosa_ble_conn_t conn;   /**< Affected connection. */
    qosa_bool_t     is_req; /**< QOSA_TRUE = peer requested; QOSA_FALSE = update applied. */
    struct {
        qosa_uint16_t interval_min; /**< Minimum connection interval in 1.25 ms units. */
        qosa_uint16_t interval_max; /**< Maximum connection interval in 1.25 ms units. */
        qosa_uint16_t latency;      /**< Peripheral latency (number of connection events). */
        qosa_uint16_t timeout;      /**< Supervision timeout in 10 ms units. */
    } param;
} qosa_ble_param_upd_t;

/**
 * @brief Security / pairing sub-event type delivered in @ref QOSA_BLE_EVT_SECURITY.
 */
typedef enum {
    QOSA_BLE_SEC_PAIR_REQ    = 0,  /**< Peer requested pairing; respond with qosa_ble_gap_sec_pair_rsp(). */
    QOSA_BLE_SEC_KEY_INPUT   = 1,  /**< Passkey input required; respond with qosa_ble_gap_sec_key_rsp(). */
    QOSA_BLE_SEC_NUM_CONFIRM = 2,  /**< Numeric comparison confirmation; respond with qosa_ble_gap_sec_num_rsp(). */
    QOSA_BLE_SEC_DONE        = 3,  /**< Pairing / encryption flow completed; check @p status. */
    QOSA_BLE_SEC_SEC_REQ     = 4,  /**< Peer requested security (slave-initiated). */
    QOSA_BLE_SEC_ENCRYPT_REQ = 5,  /**< Peer requested encryption; respond with qosa_ble_gap_sec_encrypt_rsp(). */
    QOSA_BLE_SEC_OOB_REQ     = 6,  /**< OOB data exchange requested; respond with qosa_ble_gap_sec_oob_rsp(). */
    QOSA_BLE_SEC_OOB_DATA    = 7,  /**< OOB data generation result. */
} qosa_ble_sec_evt_e;

/**
 * @brief Security event payload delivered in @ref QOSA_BLE_EVT_SECURITY.
 *
 * For @ref QOSA_BLE_SEC_PAIR_REQ, @p peer_io_cap contains the peer's IO
 * capability so the application can decide whether to accept or reject the
 * pairing request (e.g., reject NO_IO peers when MITM is required).
 *
 * For @ref QOSA_BLE_SEC_DONE, @p mitm_achieved indicates whether the
 * negotiated pairing actually achieved MITM authentication (QOSA_TRUE)
 * or fell back to an unauthenticated link (QOSA_FALSE, e.g. Just Works).
 */
typedef struct {
    qosa_ble_conn_t     conn;          /**< Connection the security event relates to. */
    qosa_ble_sec_evt_e  evt;           /**< Sub-event type. */
    qosa_ble_error_e    status;        /**< Status for QOSA_BLE_SEC_DONE; QOSA_BLE_SUCCESS otherwise. */
    qosa_uint32_t       passkey;       /**< Passkey / numeric comparison value (valid for KEY_INPUT, NUM_CONFIRM). */
    qosa_uint8_t        peer_io_cap;   /**< Peer's IO capability (see @ref qosa_ble_io_cap_e); valid for PAIR_REQ, DONE. */
    qosa_bool_t         mitm_achieved; /**< QOSA_TRUE if MITM authentication was achieved (valid for DONE). */
    qosa_uint32_t       platform_status; /**< 适配层安全事件诊断状态；不支持时为 0，禁止作为跨平台业务条件。 */
} qosa_ble_sec_t;

/**
 * @brief Scan report delivered in @ref QOSA_BLE_EVT_SCAN_REPORT.
 *
 * GAP advertising reports carry both the AD payload and report metadata.
 * Applications parse @p data as AD structures and use evt_type / PHY / SID
 * fields to distinguish legacy, extended, and periodic advertising reports.
 *
 * @p data points to the advertising or scan response payload and is valid
 * only for the duration of the callback.
 */
typedef struct {
    qosa_ble_addr_t addr;  /**< Advertiser address. */
    qosa_int8_t     rssi;  /**< RSSI in dBm. */
    qosa_int8_t     tx_pwr; /**< TX power in dBm (from advertising report). */
    qosa_uint8_t    evt_type; /**< Advertising event type (e.g., connectable, scannable). */
    qosa_uint8_t    phy_prim; /**< Primary PHY on which the report was received (1=1M, 2=2M, 3=Coded). */
    qosa_uint8_t    phy_second; /**< Secondary PHY on which the report was received (0 if n/a). */
    qosa_uint8_t    adv_sid;    /**< Advertising SID (valid only for periodic advertising). */
    qosa_ble_data_t data;       /**< Advertising / scan response data (callback-scoped). */
} qosa_ble_scan_report_t;

/**
 * @brief GATT Server read request delivered in @ref QOSA_BLE_EVT_GATTS_READ.
 */
typedef struct {
    qosa_ble_conn_t    conn;    /**< Peer connection. */
    qosa_ble_attr_id_t attr_id; /**< Local attribute being read. */
    qosa_uint16_t      offset;  /**< Read offset within the attribute value. */
} qosa_ble_read_req_t;

/**
 * @brief GATT Server read response parameter for @ref qosa_ble_gatts_read_rsp().
 */
typedef struct {
    qosa_ble_conn_t    conn;    /**< Peer connection (copied from read_req). */
    qosa_ble_attr_id_t attr_id; /**< Local attribute ID (copied from read_req). */
    qosa_ble_error_e   status;  /**< QOSA_BLE_SUCCESS on success; error code to reject. */
    qosa_ble_data_t    value;   /**< Value to return; ignored when status != QOSA_BLE_SUCCESS. */
} qosa_ble_read_rsp_t;

/**
 * @brief GATT Server write request delivered in @ref QOSA_BLE_EVT_GATTS_WRITE.
 *
 * @p value is valid only for the duration of the callback.
 */
typedef struct {
    qosa_ble_conn_t    conn;     /**< Peer connection. */
    qosa_ble_attr_id_t attr_id;  /**< Local attribute being written. */
    qosa_uint16_t      offset;   /**< Write offset within the attribute value. */
    qosa_bool_t        need_rsp; /**< QOSA_TRUE = application must call qosa_ble_gatts_write_rsp(). */
    qosa_ble_data_t    value;    /**< Data being written (callback-scoped). */
} qosa_ble_write_req_t;

/**
 * @brief GATT Server write response parameter for @ref qosa_ble_gatts_write_rsp().
 */
typedef struct {
    qosa_ble_conn_t    conn;    /**< Peer connection (copied from write_req). */
    qosa_ble_attr_id_t attr_id; /**< Local attribute ID (copied from write_req). */
    qosa_ble_error_e   status;  /**< QOSA_BLE_SUCCESS on success; error code to reject. */
} qosa_ble_write_rsp_t;

/**
 * @brief GATT Server send type (notification vs. indication).
 */
typedef enum {
    QOSA_BLE_SEND_NOTIFY   = 0,  /**< Send notification (unacknowledged). */
    QOSA_BLE_SEND_INDICATE = 1,  /**< Send indication (acknowledged by peer). */
} qosa_ble_send_type_e;

/**
 * @brief GATTS notification / indication parameters and sent-event payload.
 *
 * Used both as the input to @ref qosa_ble_gatts_send() and as the payload
 * of @ref QOSA_BLE_EVT_GATTS_SENT.
 *
 * The peer should enable the characteristic's CCCD before notifications or
 * indications are sent. The application payload is constrained by the current
 * ATT MTU (normally ATT_MTU - 3 for notification / indication values).
 */
typedef struct {
    qosa_ble_conn_t      conn;    /**< Peer connection. */
    qosa_ble_attr_id_t   attr_id; /**< Local characteristic attribute ID. */
    qosa_ble_send_type_e type;    /**< Notification or indication. */
    qosa_ble_data_t      value;   /**< Data to send; NULL in sent-event. */
} qosa_ble_send_t;

/**
 * @brief Advertising event info — delivered with @ref QOSA_BLE_EVT_ADV_START / @ref QOSA_BLE_EVT_ADV_STOP.
 *
 * Identifies which advertising set the event pertains to in multi-adv scenarios.
 */
typedef struct {
    qosa_ble_adv_handle_t handle;  /**< Advertising set that started/stopped. */
    qosa_uint8_t          act_id;  /**< Platform activity ID (for diagnostic use). */
} qosa_ble_adv_evt_t;

/**
 * @brief Link version info delivered in QOSA_BLE_EVT_LINK_VERSION.
 */
typedef struct {
    qosa_ble_conn_t conn;    /**< Owning connection. */
    qosa_uint8_t    version; /**< Bluetooth version. */
    qosa_uint16_t   company; /**< Company identifier. */
    qosa_uint16_t   sub_ver; /**< Sub-version number. */
} qosa_ble_link_ver_t;

/**
 * @brief Link features delivered in QOSA_BLE_EVT_LINK_FEATURE.
 */
typedef struct {
    qosa_ble_conn_t conn;        /**< Owning connection. */
    qosa_uint8_t    features[8]; /**< Link-layer feature bitmask (64 bits). */
} qosa_ble_link_feat_t;

/**
 * @brief Packet size update delivered in QOSA_BLE_EVT_PKT_SIZE.
 */
typedef struct {
    qosa_ble_conn_t conn;      /**< Owning connection. */
    qosa_uint16_t   tx_octets; /**< Max TX payload octets. */
    qosa_uint16_t   tx_time;   /**< Max TX time in us. */
    qosa_uint16_t   rx_octets; /**< Max RX payload octets. */
    qosa_uint16_t   rx_time;   /**< Max RX time in us. */
} qosa_ble_pkt_size_t;

/**
 * @brief Channel map update delivered in QOSA_BLE_EVT_CH_MAP.
 */
typedef struct {
    qosa_ble_conn_t conn;      /**< Owning connection. */
    qosa_uint8_t    ch_map[5]; /**< 37-bit channel map (5 bytes). */
} qosa_ble_ch_map_t;

/**
 * @brief PHY update delivered in QOSA_BLE_EVT_PHY_UPDATE.
 */
typedef struct {
    qosa_ble_conn_t conn;   /**< Owning connection. */
    qosa_uint8_t    tx_phy; /**< Current TX PHY (1=1M, 2=2M, 3=Coded). */
    qosa_uint8_t    rx_phy; /**< Current RX PHY (1=1M, 2=2M, 3=Coded). */
} qosa_ble_phy_t;

/**
 * @brief PHY reject delivered in QOSA_BLE_EVT_PHY_REJECT.
 */
typedef struct {
    qosa_ble_conn_t conn;   /**< Owning connection. */
    qosa_uint8_t    status; /**< Reject status code. */
} qosa_ble_phy_reject_t;


/**
 * @brief GATT Client discovery result — discovered service info.
 *        Delivered via @ref QOSA_BLE_EVT_GATTC_SVC_DISC.
 */
typedef struct {
    qosa_ble_uuid_t uuid;      /**< Service UUID. */
    qosa_uint16_t   start_hdl; /**< Service start handle. */
    qosa_uint16_t   end_hdl;   /**< Service end handle. */
} qosa_ble_gattc_svc_info_t;

/**
 * @brief GATT Client discovery result — discovered characteristic info.
 *        Delivered via @ref QOSA_BLE_EVT_GATTC_CHAR_DISC.
 */
typedef struct {
    qosa_ble_uuid_t uuid;      /**< Characteristic UUID. */
    qosa_uint16_t   decl_hdl;  /**< Characteristic declaration handle. */
    qosa_uint16_t   val_hdl;   /**< Characteristic value handle. */
    qosa_uint8_t    prop;      /**< Characteristic properties (GATT_PROP_*). */
} qosa_ble_gattc_char_info_t;

/**
 * @brief GATT Client read response data.
 *        Delivered via @ref QOSA_BLE_EVT_GATTC_READ.
 */
typedef struct {
    qosa_ble_conn_t conn;      /**< Connection handle. */
    qosa_uint16_t   handle;    /**< Remote attribute handle that was read. */
    qosa_ble_data_t value;     /**< Attribute value data. */
} qosa_ble_gattc_read_info_t;

/**
 * @brief GATT Client write response info.
 *        Delivered via @ref QOSA_BLE_EVT_GATTC_WRITE.
 */
typedef struct {
    qosa_ble_conn_t  conn;   /**< Connection handle. */
    qosa_uint16_t    handle; /**< Remote attribute handle that was written. */
    qosa_ble_error_e status; /**< Write result reported by the peer. */
} qosa_ble_gattc_write_info_t;

/**
 * @brief GATT Client notification / indication data.
 *        Delivered via @ref QOSA_BLE_EVT_GATTC_NOTIFY / @ref QOSA_BLE_EVT_GATTC_INDICATE.
 *
 * @p value.data is valid only for the duration of the callback.
 */
typedef struct {
    qosa_ble_conn_t conn;   /**< Connection handle. */
    qosa_uint16_t   handle; /**< Remote characteristic value handle. */
    qosa_ble_data_t value;  /**< Notified / indicated value (callback-scoped). */
} qosa_ble_gattc_notify_info_t;

/**
 * @brief GATT Client discovery result — discovered descriptor info.
 *        Delivered via @ref QOSA_BLE_EVT_GATTC_DESC_DISC.
 */
typedef struct {
    qosa_ble_uuid_t uuid;   /**< Descriptor UUID. */
    qosa_uint16_t   handle; /**< Descriptor handle. */
} qosa_ble_gattc_desc_info_t;

/**
 * @brief RSSI read result.
 *        Delivered via @ref QOSA_BLE_EVT_RSSI when using async mode.
 */
typedef struct {
    qosa_ble_conn_t conn;   /**< Connection handle. */
    qosa_int8_t     rssi;   /**< RSSI value in dBm. */
} qosa_ble_rssi_t;

/**
 * @brief RF test TX parameters (passed to @ref qosa_ble_rf_test_tx_start).
 *
 * @p pwr: 0-4 = power index (0=max ~+8 dBm, 4=min ~-12 dBm).
 * Values >4 are treated as raw platform register values.
 */
typedef struct {
    qosa_ble_rf_test_phy_e          phy;      /**< PHY: 1M / 2M / Coded. */
    qosa_ble_rf_test_payload_e      payload;  /**< Payload pattern (PRBS9, 11110000, etc.). */
    qosa_uint8_t                    ch;       /**< BLE channel (0-39). */
    qosa_uint8_t                    pwr;      /**< TX power index (0-4, 0=max); >4 = raw register. */
    qosa_uint16_t                   len;      /**< Packet length in bytes. */
    qosa_ble_rf_test_bt_pkt_type_e  pkt_type; /**< BT packet type (BT TX only). */
    qosa_ble_rf_test_cw_offset_e    cw_offset;/**< CW offset (CW TX only). */
} qosa_ble_rf_test_tx_t;

/**
 * @brief RF test RX parameters (passed to @ref qosa_ble_rf_test_rx_start).
 */
typedef struct {
    qosa_ble_rf_test_phy_e          phy;       /**< PHY: 1M / 2M / Coded. */
    qosa_uint8_t                    ch;        /**< BLE channel (0-39). */
    qosa_ble_rf_test_mod_idx_e      mod_idx;   /**< Modulation index (standard / stable). */
    qosa_uint32_t                   timeout_ms;/**< RX timeout in milliseconds; 0 = wait forever. */
    qosa_ble_rf_test_bt_pkt_type_e  pkt_type;  /**< BT packet type (BT RX only). */
    qosa_ble_rf_test_payload_e      payload;   /**< Expected payload pattern. */
    qosa_uint8_t                    mac[QOSA_BLE_ADDR_LEN]; /**< Whitelist MAC filter (BT RX only). */
} qosa_ble_rf_test_rx_t;

/**
 * @brief RF test RX statistics returned by @ref qosa_ble_rf_test_rx_stop.
 */
typedef struct {
    qosa_uint32_t total_pkt; /**< Total received packets. */
    qosa_uint32_t crc_ok;    /**< Packets with valid CRC. */
    qosa_uint32_t crc_err;   /**< Packets with CRC error. */
    qosa_int8_t   rssi_avg;  /**< Average RSSI (dBm). */
} qosa_ble_rf_test_rx_result_t;

/**
 * @brief RF test status returned by @ref qosa_ble_rf_test_status_get.
 */
typedef struct {
    qosa_uint8_t              rf_mode;   /**< RF mode (0=Normal, 1=Test). */
    qosa_uint8_t              dtm;       /**< DTM state (0=Off, 1=On). */
    qosa_ble_rf_test_state_e  rf_state;  /**< Current RF state (Idle/TX/RX). */
    qosa_ble_rf_test_phy_e    phy;       /**< Current PHY. */
    qosa_uint8_t              ch;        /**< Current channel. */
} qosa_ble_rf_test_status_t;

/**
 * @brief DTM (Direct Test Mode) parameters for @ref qosa_ble_rf_test_dtm().
 */
typedef struct {
    qosa_uint8_t   state; /**< 0 = exit DTM, 1 = enter DTM. */
    qosa_uint32_t  baud;  /**< UART baud rate (115200 or 921600); only valid when state=1. */
} qosa_ble_rf_test_dtm_t;

/**
 * @brief OOB data
 */
typedef struct {
    qosa_ble_conn_t conn;              /**< Connection handle. */
    qosa_uint8_t    status;            /**< OOB generation status. */
    qosa_uint8_t    loc_rand[16];      /**< Local random value (r). */
    qosa_uint8_t    loc_conf_value[16];/**< Local confirm value (Ca/Cb). */
} qosa_ble_sec_oob_data_t;

/**
 * @brief Link active info — @ref QOSA_BLE_EVT_LINK_ACTIVE_INFO.
 */
typedef struct {
    qosa_ble_conn_t conn;           /**< Connection handle. */
    qosa_uint8_t    csa_sel;        /**< Channel Selection Algorithm #. */
    qosa_uint8_t    hop_increase;   /**< Hop increment value. */
    qosa_uint8_t    tx_phy;         /**< TX PHY. */
    qosa_uint8_t    rx_phy;         /**< RX PHY. */
    qosa_uint8_t    ch_map[5];      /**< 37-bit channel map (5 bytes). */
    qosa_uint8_t    peer_device_role;/**< Peer device role (0=Master, 1=Slave). */
    qosa_uint8_t    last_unmapped_ch;/**< Last unmapped channel index. */
    qosa_uint16_t   latency;        /**< Connection slave latency. */
    qosa_uint16_t   con_interval;   /**< Connection interval (1.25 ms units). */
    qosa_uint32_t   access_code;    /**< Link layer access address. */
    qosa_uint32_t   crc;            /**< CRC initialization value. */
    qosa_uint16_t   master_sca;     /**< Master sleep clock accuracy. */
    qosa_uint16_t   event_counter;  /**< Connection event counter. */
} qosa_ble_link_active_info_t;

/**
 * @brief Connection snapshot — @ref qosa_ble_gap_get_conn_info().
 */
typedef struct {
    qosa_ble_conn_role_e role;       /**< Connection role (Central/Peripheral). */
    qosa_ble_addr_t      peer_addr;  /**< Peer device address. */
    qosa_uint16_t        interval;   /**< Connection interval (1.25 ms units). */
    qosa_uint16_t        latency;    /**< Connection slave latency. */
    qosa_uint16_t        timeout;    /**< Supervision timeout (10 ms units). */
    qosa_uint8_t         tx_phy;     /**< TX PHY. */
    qosa_uint8_t         rx_phy;     /**< RX PHY. */
    qosa_uint16_t        mtu;        /**< Current ATT MTU. */
    qosa_bool_t          encrypted;  /**< Link is encrypted. */
    qosa_bool_t          bonded;     /**< Peer has active bond. */
} qosa_ble_conn_snapshot_t;



/*===========================================================================
 * Generic Event
 *==========================================================================*/

/**
 * @brief Generic BLE event delivered to the application callback.
 *
 * - @p id identifies the event; it is an enum value, not a bitmask.
 * - @p status carries an overall status for the event.
 * - @p user_data is the opaque pointer from @ref qosa_ble_cb_cfg_t.
 * - @p data is a union keyed by @p id; only the documented member is valid.
 *   Status-only events have no data payload; do not read their union.
 *   On failure, result buffers and negotiated values must not be read.
 *   For QOSA_BLE_EVT_SECURITY, data.sec is always the active member; standalone
 *   OOB data is delivered using QOSA_BLE_EVT_OOB_DATA and data.oob_data.
 * - The entire event and any buffer pointers inside @p data are valid only
 *   for the duration of the callback.
 */
typedef struct {
    qosa_ble_evt_id_e id;       /**< Event identifier (not a bitmask). */
    qosa_ble_error_e  status;   /**< General event status. */
    void             *user_data;/**< Opaque user context pointer from callback config. */
    union {
        qosa_ble_conn_info_t               conn; /**< QOSA_BLE_EVT_CONN. */
        qosa_ble_disc_t                    disc; /**< QOSA_BLE_EVT_DISC. */
        qosa_ble_mtu_upd_t                 mtu; /**< QOSA_BLE_EVT_MTU. */
        qosa_ble_param_upd_t               param; /**< QOSA_BLE_EVT_PARAM / QOSA_BLE_EVT_PARAM_REJECT. */
        qosa_ble_sec_t                     sec; /**< QOSA_BLE_EVT_SECURITY. */
        qosa_ble_scan_report_t             scan; /**< QOSA_BLE_EVT_SCAN_REPORT. */
        qosa_ble_adv_evt_t                 adv; /**< QOSA_BLE_EVT_ADV_START / QOSA_BLE_EVT_ADV_STOP. */
        qosa_ble_read_req_t                read_req; /**< QOSA_BLE_EVT_GATTS_READ. */
        qosa_ble_write_req_t               write_req; /**< QOSA_BLE_EVT_GATTS_WRITE. */
        qosa_ble_send_t                    sent; /**< QOSA_BLE_EVT_GATTS_SENT. */
        qosa_ble_link_ver_t                link_ver; /**< QOSA_BLE_EVT_LINK_VERSION / QOSA_BLE_EVT_LINK_VERSION_REQ. */
        qosa_ble_link_feat_t               link_feat; /**< QOSA_BLE_EVT_LINK_FEATURE / QOSA_BLE_EVT_LINK_FEATURE_REQ. */
        qosa_ble_pkt_size_t                pkt_size; /**< QOSA_BLE_EVT_PKT_SIZE / QOSA_BLE_EVT_PKT_SIZE_EXCHANGE. */
        qosa_ble_ch_map_t                  ch_map; /**< QOSA_BLE_EVT_CH_MAP. */
        qosa_ble_phy_t                     phy; /**< QOSA_BLE_EVT_PHY_UPDATE / QOSA_BLE_EVT_CONN_PHY_QUERY. */
        qosa_ble_phy_reject_t              phy_reject; /**< QOSA_BLE_EVT_PHY_REJECT. */
        qosa_ble_per_sync_established_t    per_sync; /**< QOSA_BLE_EVT_PER_SYNC_ESTABLISHED. */
        qosa_ble_gattc_svc_info_t          gattc_svc; /**< QOSA_BLE_EVT_GATTC_SVC_DISC. */
        qosa_ble_gattc_char_info_t         gattc_char; /**< QOSA_BLE_EVT_GATTC_CHAR_DISC. */
        qosa_ble_gattc_desc_info_t         gattc_desc; /**< QOSA_BLE_EVT_GATTC_DESC_DISC. */
        qosa_ble_gattc_read_info_t         gattc_read; /**< QOSA_BLE_EVT_GATTC_READ / QOSA_BLE_EVT_GATTC_READ_UUID. */
        qosa_ble_gattc_write_info_t        gattc_write; /**< QOSA_BLE_EVT_GATTC_WRITE. */
        qosa_ble_gattc_notify_info_t       gattc_notify; /**< QOSA_BLE_EVT_GATTC_NOTIFY / QOSA_BLE_EVT_GATTC_INDICATE. */
        qosa_ble_rssi_t                    rssi; /**< QOSA_BLE_EVT_RSSI. */
        qosa_ble_rf_test_rx_result_t       rf_test_rx; /**< QOSA_BLE_EVT_RF_TEST_RX_TIMEOUT. */
        qosa_ble_sec_oob_data_t            oob_data; /**< QOSA_BLE_EVT_OOB_DATA. */
        qosa_ble_link_active_info_t        link_info; /**< QOSA_BLE_EVT_LINK_ACTIVE_INFO. */
        qosa_ble_conn_snapshot_t           conn_info; /**< From qosa_ble_gap_get_conn_info(). */
        qosa_ble_att_info_evt_t            att_info; /**< QOSA_BLE_EVT_GATTS_ATT_INFO. */
        qosa_ble_peer_name_t               peer_name; /**< QOSA_BLE_EVT_PEER_NAME. */
        qosa_ble_peer_appearance_t         peer_appearance; /**< QOSA_BLE_EVT_PEER_APPEARANCE. */
        qosa_ble_conn_evt_t                conn_evt; /**< QOSA_BLE_EVT_PAIRING_CANCEL / QOSA_BLE_EVT_SVC_CHANGED /
                                                        QOSA_BLE_EVT_GATTC_DISCOVER / QOSA_BLE_EVT_GATT_LINK_CREATE /
                                                        QOSA_BLE_EVT_GATT_LINK_LOST / QOSA_BLE_EVT_SLAVE_PREF_PARAM /
                                                        QOSA_BLE_EVT_PER_ADV_SYNC_TRANS_CMP. */
        qosa_uint8_t                       raw[128]; /**< Reserved storage; not a public event payload. */
    } data;
} qosa_ble_evt_t;

/*===========================================================================
 * Callback
 *==========================================================================*/

/**
 * @brief BLE event callback function signature.
 *
 * @param evt  Event structure; valid only within the call.  Application
 *             must copy any data it needs to retain.
 */
typedef void (*qosa_ble_cb_t)(const qosa_ble_evt_t *evt);

/**
 * @brief Callback configuration passed to @ref qosa_ble_init() or
 *        @ref qosa_ble_set_callback().
 */
typedef struct {
    qosa_ble_cb_t  cb;          /**< Callback function; NULL disables events. */
    void          *user_data;   /**< Opaque pointer passed back in evt->user_data. */
} qosa_ble_cb_cfg_t;

/**
 * @brief Per-service GATT Server event callback function signature.
 *
 * Each registered GATT service can optionally have its own callback.
 * Only GATT Server events (QOSA_BLE_EVT_GATTS_READ, QOSA_BLE_EVT_GATTS_WRITE,
 * QOSA_BLE_EVT_GATTS_SENT) related to this service are dispatched to it.
 * Non-GATT events (CONN/DISC/ADV/etc.) still go to the global callback.
 *
 * When cb is NULL (default), the global callback set via @ref qosa_ble_init()
 * handles all events (backward compatible).
 *
 * @param evt  Event structure; valid only within the call.
 */
typedef void (*qosa_ble_gatts_service_cb_t)(const qosa_ble_evt_t *evt);

/*===========================================================================
 * Configuration Structs
 *==========================================================================*/

/**
 * @brief BLE stack open configuration.
 *
 * @p default_addr is an optional project fallback used only when no valid
 * persistent local address exists.
 */
typedef struct {
    qosa_ble_cb_cfg_t cb_cfg;              /**< Initial event callback configuration. */
    const char       *device_name;         /**< GAP device name string (may be NULL if not set). */
    qosa_uint16_t     device_name_len;     /**< GAP device name length in bytes (0 if no name). */
    qosa_uint16_t     device_appearance;   /**< GAP device appearance value (0 = unknown, see @ref QOSA_BLE_APPEARANCE_UNKNOWN). */
    qosa_ble_addr_t   default_addr;        /**< Project fallback; all-zero value selects the platform UID fallback. */
} qosa_ble_cfg_t;

/**
 * @brief Per-service GATT registration configuration.
 *
 * Passed to @ref qosa_ble_gatts_add_service(). The @p attrs array
 * should have static lifetime; the stack does not copy it.
 * @p cb may be NULL to use the global callback set via qosa_ble_init().
 */
typedef struct {
    const qosa_ble_attr_t      *attrs;  /**< Pointer to ordered attribute array. */
    qosa_uint16_t               count;  /**< Number of entries in @p attrs. */
    qosa_ble_gatts_service_cb_t cb;     /**< Optional per-service callback; NULL for global. */
} qosa_ble_gatts_svc_cfg_t;

/**
 * @brief Platform BLE capability descriptor.
 *
 * Returned by @ref qosa_ble_get_cap(); all fields are read-only.
 */
typedef struct {
    qosa_bool_t    periph;        /**< Peripheral role supported. */
    qosa_bool_t    central;       /**< Central role supported. */
    qosa_bool_t    phy_2m;        /**< LE 2M PHY supported. */
    qosa_bool_t    phy_update;    /**< PHY update procedure supported. */
    qosa_bool_t    data_len_ext;  /**< Data length extension supported. */
    qosa_bool_t    security;      /**< Pairing / bonding / encryption supported. */
    qosa_bool_t    ext_adv;       /**< Extended Advertising (BLE 5.0) supported. */
    qosa_bool_t    periodic_adv;  /**< Periodic Advertising (BLE 5.0) supported. */
    qosa_uint8_t   max_conn;      /**< Maximum simultaneous connections. */
    qosa_uint8_t   max_bond;      /**< Maximum bonded devices. */
    qosa_uint16_t  max_mtu;       /**< Maximum ATT MTU. */
    qosa_uint8_t   max_adv_data;  /**< Maximum legacy advertising data length (31 bytes). */
    qosa_uint16_t  max_ext_adv_data; /**< Maximum extended advertising data length (255 bytes). */
} qosa_ble_cap_t;

/**
 * @brief BLE run-time status snapshot.
 *
 * Returned by @ref qosa_ble_get_info().
 */
typedef struct {
    qosa_bool_t   opened;      /**< Stack has been opened via qosa_ble_init(). */
    qosa_bool_t   ready;       /**< Stack is ready for operations. */
    qosa_uint8_t  adv_cnt;     /**< Number of currently active advertising sets. */
    qosa_bool_t   scan_on;     /**< Scanning is currently active. */
    qosa_bool_t   connecting;  /**< A central connection attempt is in progress. */
    qosa_uint8_t  conn_num;       /**< Total active connections. */
    qosa_uint8_t  periph_conn_num;/**< Active Peripheral-role connections. */
    qosa_uint8_t  central_conn_num;/**< Active Central-role connections. */
} qosa_ble_info_t;

/**
 * @brief Advertising parameters for @ref qosa_ble_gap_adv_set().
 *
 * Only fields explicitly documenting a default accept 0 as unspecified.
 * Other zero values retain the meaning of their enum or field.
 * Advertising intervals use 0.625 ms units, periodic intervals use 1.25 ms
 * units, and advertising duration uses 10 ms units (Bluetooth Core, Vol 4,
 * Part E, LE advertising commands).
 *
 * Extended/Periodic fields (second_phy, adv_sid, max_skip, per_adv_interval,
 * per_adv_data) are only meaningful when mode is an Extended (0x11–0x16)
 * or Periodic (0x21–0x22) advertising mode; they are ignored in Legacy modes.
 * peer_addr applies to all directed modes, including Legacy directed modes.
 */
typedef struct {
    qosa_ble_adv_mode_e mode;      /**< 广播模式；@ref QOSA_BLE_ADV_MODE_NONE 使用 @ref QOSA_BLE_ADV_MODE_UNDIRECT。 */
    qosa_ble_data_t adv_data;  /**< 广播数据 payload（由协议栈复制）。Legacy 模式最大 31 字节，Extended 模式最大 255 字节。 */
    qosa_ble_data_t rsp_data;  /**< 扫描响应数据 payload（由协议栈复制）。仅 Legacy 可扫描模式有效。 */
    qosa_uint16_t   interval;  /**< 广播间隔，单位 0.625 ms；0 = 平台默认值。
                                   Legacy 非高占空比模式范围 0x0020–0x4000；Extended 非零值至少为 0x0020，
                                   且受本字段 16 位宽度限制。高占空比定向广播忽略此字段。 */
    qosa_uint16_t   timeout;   /**< 广播持续时间，单位 10 ms；0 = 无应用指定的超时；高占空比定向广播仍受协议规定的时限约束。 */

    /* ---- 广播发现/过滤/信道/地址控制 ---- */
    qosa_ble_adv_disc_mode_e  disc_mode;     /**< 可发现模式 (@ref qosa_ble_adv_disc_mode_e)；0 = Non-Disc.\n
                                                  影响 AD Flags 和 host 过滤行为。 */
    qosa_ble_adv_filter_policy_e filt_policy; /**< 广播过滤策略 (@ref qosa_ble_adv_filter_policy_e)；0 = 允许所有.\n
                                                  与白名单配合使用实现链路层硬件过滤。 */
    qosa_ble_adv_chan_map_e   adv_chnl_map;  /**< 广播信道位掩码 (@ref qosa_ble_adv_chan_map_e)；@ref QOSA_BLE_ADV_CHAN_NONE = 默认全部信道.\n
                                                  @ref QOSA_BLE_ADV_CHAN_ALL 表示 37+38+39。 */
    qosa_ble_addr_type_e      own_addr_type; /**< 自身地址类型；0 = @ref QOSA_BLE_ADDR_PUBLIC。
                                                  Static Random 必须显式指定 @ref QOSA_BLE_ADDR_RANDOM_STATIC。 */

    /* ---- BLE 5.0 Extended / Periodic Advertising ---- */
    qosa_ble_phy_e  primary_phy;     /**< Primary Advertising PHY (@ref qosa_ble_phy_e)；@ref QOSA_BLE_PHY_NONE = LE 1M.
                                          Legacy 仅允许 LE 1M；Extended Primary 允许 LE 1M/LE Coded，不允许 LE 2M。 */
    qosa_ble_phy_e  second_phy;      /**< Secondary Advertising PHY (@ref qosa_ble_phy_e)；@ref QOSA_BLE_PHY_NONE = LE 1M.
                                          仅 Extended/Periodic 模式有效。LE 2M 提高吞吐，LE Coded 延长距离。 */
    qosa_uint8_t    adv_sid;         /**< Advertising SID (0x00–0x0F)；仅 Extended/Periodic 模式有效.
                                          用于区分同一设备上的多个广播集。0 = 平台自动分配。 */
    qosa_uint8_t    max_skip;        /**< AUX_ADV_IND 最大跳过事件数；0 = 每个 Primary 事件都发送 Auxiliary.
                                          仅 Extended 模式有效。增大可降低功耗。 */
    qosa_uint16_t   per_adv_interval;/**< 周期性广播间隔，单位 1.25 ms；仅 Periodic 模式有效。
                                          非零范围 0x0006–0xFFFF；0 = 平台默认值。 */
    qosa_ble_addr_t peer_addr;       /**< 定向广播目标地址；仅定向模式 (DIRECT) 有效.
                                          type 为 QOSA_BLE_ADDR_PUBLIC / QOSA_BLE_ADDR_RANDOM_STATIC。 */
    qosa_ble_data_t per_adv_data;  /**< 周期性广播数据 payload（由协议栈复制）。仅 Periodic 模式有效，最大 255 字节.\n                                        广播启动后可通过 @ref qosa_ble_gap_per_adv_data_set() 动态更新。 */
} qosa_ble_adv_t;

/**
 * @brief Periodic Advertising Synchronization parameters for @ref qosa_ble_gap_per_sync_start().
 *
 * Configures how the Scanner synchronizes to a remote advertiser's periodic
 * advertising train.  Mirrors BTDM @ref gap_per_sync_param_t.
 */
typedef struct {
    qosa_ble_per_sync_type_e type;     /**< Sync type: General, Selective, or PAST. */
    qosa_ble_addr_t          adv_addr; /**< Advertiser address (used for General/Selective). */
    qosa_uint16_t            skip;     /**< Max periodic adv events to skip after successful rx (max 499). */
    qosa_uint16_t            sync_to;  /**< Sync timeout in 10 ms units (100 ms – 163.84 s). */
    qosa_ble_conn_t          conn;     /**< Connection for PAST sync info reception (only for PAST type). */
    qosa_uint8_t             adv_sid;  /**< Advertising SID (0x00-0x0F). */
} qosa_ble_per_sync_param_t;

/**
 * @brief PAST (Periodic Advertising Sync Transfer) parameters.
 *
 * Passed to @ref qosa_ble_gap_per_adv_sync_trans().
 */
typedef struct {
    qosa_ble_conn_t          conn;       /**< Connection handle for sync transfer. */
    qosa_ble_adv_handle_t    adv_handle; /**< Periodic advertising set handle. */
    qosa_uint16_t            serv_data;  /**< Service data for sync transfer. */
} qosa_ble_per_adv_sync_trans_t;

/**
 * @brief BLE scan type (passive or active).
 */
typedef enum {
    QOSA_BLE_SCAN_PASSIVE = 0,  /**< Passive scanning (no scan requests sent). */
    QOSA_BLE_SCAN_ACTIVE  = 1,  /**< Active scanning (scan requests sent to advertisers). */
} qosa_ble_scan_type_e;

/**
 * @brief Scanning parameters for @ref qosa_ble_gap_scan_start().
 */
typedef struct {
    qosa_ble_scan_type_e    type;       /**< Passive or active scan. */
    qosa_uint16_t           interval;   /**< Scan interval (0.625 ms units); 0 = platform default.
                                             Range [4, 16384] per Vol 6, Part B, §4.4.3. */
    qosa_uint16_t           window;     /**< Scan window (0.625 ms units); must &lt;= interval; 0 = platform default.
                                             Range [4, 16384] per Vol 6, Part B, §4.4.3. */
    qosa_uint32_t           duration;   /**< Scan duration (10 ms units); 0 = scan until stopped.
                                             Nonzero range: 0x0001–0xFFFF; larger values are invalid. */
    qosa_bool_t             dup_filter; /**< QOSA_TRUE = filter duplicate advertising reports. */
    qosa_ble_phy_e          phy_mode;   /**< PHY to scan on (@ref qosa_ble_phy_e); @ref QOSA_BLE_PHY_NONE = LE 1M default; LE 2M is invalid for scanning. */
    qosa_ble_scan_op_mode_e mode;       /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking). */
} qosa_ble_scan_t;

/**
 * @brief Connection timing parameters (in Bluetooth-spec units).
 *
 * The interval is in units of 1.25 ms, and the supervision timeout is in
 * units of 10 ms, matching the Bluetooth Core Specification.
 * Valid intervals are 0x0006–0x0C80 with interval_min <= interval_max;
 * latency is 0–499 and timeout is 0x000A–0x0C80. In these integer units,
 * timeout * 4 must be greater than (latency + 1) * interval_max.
 * After resolving their documented defaults, ce_len_min must not exceed
 * ce_len_max. Invalid combinations return
 * @ref QOSA_BLE_INVALID_PARAM_ERR.
 */
typedef struct {
    qosa_uint16_t interval_min; /**< Minimum connection interval (1.25 ms units). */
    qosa_uint16_t interval_max; /**< Maximum connection interval (1.25 ms units). */
    qosa_uint16_t latency;      /**< Peripheral latency (number of connection events). */
    qosa_uint16_t timeout;      /**< Supervision timeout (10 ms units). */
    qosa_uint16_t ce_len_min;   /**< Minimum Connection Event Duration (0.625 ms units); 0 = default. */
    qosa_uint16_t ce_len_max;   /**< Maximum Connection Event Duration (0.625 ms units); 0 = default. */

} qosa_ble_conn_param_t;

/**
 * @brief Central connection initiation parameters for @ref qosa_ble_gap_connect().
 */
typedef struct {
    qosa_ble_addr_t         peer;          /**< Target peer address. */
    qosa_ble_conn_param_t   param;         /**< Requested connection parameters. */
    qosa_ble_addr_type_e    own_addr_type; /**< Local address type to use during connection;
                                                0 = QOSA_BLE_ADDR_PUBLIC; Static Random must be selected explicitly. */
    qosa_ble_phy_e          phy_mode;      /**< PHY to initiate connection on (@ref qosa_ble_phy_e);
                                                @ref QOSA_BLE_PHY_NONE = LE 1M; LE 2M is invalid for initiation. */
    qosa_ble_connect_mode_e mode;          /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking). */
} qosa_ble_conn_cfg_t;

/**
 * @brief Preferred connection parameters (peripheral-side response).
 *
 * Passed to @ref qosa_ble_gap_slave_pref_param_rsp() in response to a
 * preferred connection parameter request (@ref QOSA_BLE_EVT_SLAVE_PREF_PARAM).
 */
typedef struct {
    qosa_ble_conn_t  conn;           /**< Connection handle. */
    qosa_uint16_t    con_intv_min;   /**< Preferred minimum connection interval (1.25 ms units). */
    qosa_uint16_t    con_intv_max;   /**< Preferred maximum connection interval (1.25 ms units). */
    qosa_uint16_t    slave_latency;  /**< Preferred slave latency. */
    qosa_uint16_t    conn_timeout;   /**< Preferred supervision timeout (10 ms units). */
} qosa_ble_conn_pref_param_t;

/**
 * @brief GATT Client read parameters.
 *
 * Used as input to @ref qosa_ble_gattc_read(); the event response payload
 * is platform-defined.
 */
typedef struct {
    qosa_ble_conn_t             conn;   /**< Peer connection. */
    qosa_uint16_t               handle; /**< Remote attribute handle. */
    qosa_uint16_t               offset; /**< Read offset within the attribute value. */
    qosa_ble_gattc_read_mode_e  mode;   /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking). */
} qosa_ble_gattc_read_t;

/**
 * @brief GATT Client write parameters.
 *
 * Used as input to @ref qosa_ble_gattc_write(); the event response payload
 * is platform-defined.
 */
typedef struct {
    qosa_ble_conn_t conn;   /**< Peer connection. */
    qosa_uint16_t   handle; /**< Remote attribute handle. */
    qosa_uint16_t   offset; /**< Write offset within the attribute value. */
    qosa_ble_data_t value;  /**< Data to write. */
} qosa_ble_gatt_write_t;

/**
 * @brief GATT Client discovery type — selects the discovery scope.
 *
 * Used as the @p type field in @ref qosa_ble_gattc_discover_t.
 */
typedef enum {
    QOSA_BLE_GATTC_DISCOVER_ALL  = 0,  /**< Full scan: discover all services, then all characteristics. */
    QOSA_BLE_GATTC_DISCOVER_SVC  = 1,  /**< Discover services (optionally filtered by @p uuid). */
    QOSA_BLE_GATTC_DISCOVER_CHAR = 2,  /**< Discover characteristics in [@p start_hdl, @p end_hdl] (optionally filtered by @p uuid). */
    QOSA_BLE_GATTC_DISCOVER_DESC = 3,  /**< Discover descriptors in [@p start_hdl, @p end_hdl]. */
} qosa_ble_gattc_discover_type_e;

/**
 * @brief Unified GATT Client discovery parameters.
 *
 * Select the discovery scope with @p type:
 * - @ref QOSA_BLE_GATTC_DISCOVER_ALL  : full scan (services → characteristics).
 * - @ref QOSA_BLE_GATTC_DISCOVER_SVC  : discover services (filter by @p uuid; size=NONE = all).
 * - @ref QOSA_BLE_GATTC_DISCOVER_CHAR : discover characteristics in handle range (filter by @p uuid).
 * - @ref QOSA_BLE_GATTC_DISCOVER_DESC : discover descriptors in handle range.
 *
 * Fields @p start_hdl and @p end_hdl are only meaningful for CHAR / DESC types.
 * Field @p uuid is only meaningful for SVC / CHAR types (set size=NONE for all).
 */
typedef struct {
    qosa_ble_conn_t                conn;       /**< Peer connection. */
    qosa_ble_gattc_discover_type_e type;       /**< Discovery scope (@ref qosa_ble_gattc_discover_type_e). */
    qosa_uint16_t                  start_hdl;  /**< Start handle (CHAR / DESC types). */
    qosa_uint16_t                  end_hdl;    /**< End handle (CHAR / DESC types). */
    qosa_ble_uuid_t                uuid;       /**< UUID filter (SVC / CHAR types); set size=@ref QOSA_BLE_UUID_SIZE_NONE for all. */
} qosa_ble_gattc_discover_t;
/**
 * @brief GATT Client CCCD subscription parameters for @ref qosa_ble_gattc_subscribe().
 *
 * @p handle is the remote characteristic value handle.  This function writes the
 * appropriate CCCD value to the descriptor at @p handle + 1.
 * @p type selects notification (1, @ref QOSA_BLE_SUBSCRIBE_NTF) or indication
 * (2, @ref QOSA_BLE_SUBSCRIBE_IND).  Set to 0 for auto-detect (prefers NTF
 * over IND when both are available).
 */
#define QOSA_BLE_SUBSCRIBE_NTF  1U  /**< Enable notifications. */
#define QOSA_BLE_SUBSCRIBE_IND  2U  /**< Enable indications. */

typedef struct {
    qosa_ble_conn_t conn;   /**< Peer connection. */
    qosa_uint16_t   handle; /**< Remote characteristic value handle to subscribe to. */
    qosa_uint8_t    type;   /**< @ref QOSA_BLE_SUBSCRIBE_NTF or @ref QOSA_BLE_SUBSCRIBE_IND. */
} qosa_ble_subscribe_t;

/**
 * @brief GATT Client Write Command parameters — Write Without Response.
 *
 * Used with @ref qosa_ble_gattc_write_cmd().  Unlike @ref qosa_ble_gattc_write(),
 * this issues an ATT Write Command which does NOT wait for a peer response.
 * Ideal for high-speed streaming scenarios.
 */
typedef struct {
    qosa_ble_conn_t conn;   /**< Peer connection. */
    qosa_uint16_t   handle; /**< Remote attribute handle. */
    qosa_uint16_t   offset; /**< Write offset within the attribute value. */
    qosa_ble_data_t value;  /**< Data to write. */
} qosa_ble_gattc_write_cmd_t;

typedef struct {
    qosa_ble_conn_t             conn;       /**< Peer connection. */
    qosa_uint16_t               start_hdl;  /**< Search start handle. */
    qosa_uint16_t               end_hdl;    /**< Search end handle. */
    qosa_ble_uuid_t             uuid;       /**< Characteristic UUID to read. */
    qosa_ble_gattc_read_mode_e  mode;   /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking). */
} qosa_ble_gattc_read_uuid_t;

typedef struct {
    qosa_ble_conn_t conn;   /**< Peer connection. */
    qosa_uint16_t   handle; /**< Characteristic value handle to unsubscribe from. */
} qosa_ble_gattc_unsubscribe_t;

typedef struct {
    qosa_ble_conn_t             conn;    /**< Peer connection. */
    qosa_uint8_t                att_nb;  /**< Number of attribute handles to read. */
    const qosa_uint16_t        *handles; /**< Array of attribute handles (att_nb entries). */
    qosa_ble_gattc_read_mode_e  mode;   /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking). */
} qosa_ble_gattc_read_multi_t;

typedef struct {
    qosa_ble_conn_t conn;       /**< Peer connection. */
    qosa_uint16_t   start_hdl;  /**< Start handle of event registration range. */
    qosa_uint16_t   end_hdl;    /**< End handle of event registration range. */
} qosa_ble_gattc_event_reg_t;

typedef struct {
    qosa_uint16_t   start_hdl;  /**< Start handle of changed range. */
    qosa_uint16_t   end_hdl;    /**< End handle of changed range. */
    qosa_bool_t     all;        /**< QOSA_TRUE = indicate all services changed. */
    qosa_ble_conn_t conn;       /**< Connection to send indication to. */
} qosa_ble_svc_changed_t;

/**
 * @brief Parameters for @ref qosa_ble_gatts_att_info_change().
 *
 * Change a GATT attribute's UUID or permissions at runtime.
 * Set @p new_uuid->size = @ref QOSA_BLE_UUID_SIZE_NONE to keep current UUID;
 * set @p new_prop = 0 to keep current permissions.
 */
typedef struct {
    qosa_uint8_t        svc_id;    /**< Service ID from @ref qosa_ble_gatts_add_service(). */
    qosa_ble_attr_id_t  attr_id;   /**< Attribute ID within the service. */
    const qosa_ble_uuid_t *new_uuid; /**< New UUID; set size=@ref QOSA_BLE_UUID_SIZE_NONE to keep current, or NULL. */
    qosa_uint16_t       new_prop;  /**< New properties bitmask (@ref QOSA_BLE_GATT_PROP_*); 0 = keep current. */
} qosa_ble_gatts_att_info_t;

/**
 * @brief Parameters for @ref qosa_ble_gatts_get_svc_hdl().
 *
 * Query the ATT handle range of a local GATT service.
 * @p start_hdl and @p end_hdl are output fields filled by the API.
 */
typedef struct {
    qosa_uint8_t   svc_id;     /**< [in] Service ID from @ref qosa_ble_gatts_add_service(). */
    qosa_uint16_t  start_hdl;  /**< [out] Service ATT start handle. */
    qosa_uint16_t  end_hdl;    /**< [out] Service ATT end handle. */
} qosa_ble_gatts_svc_hdl_t;

/**
 * @brief 链路数据长度交换参数（SYNC/ASYNC 双模）。
 *
 * @p mode=SYNC 时阻塞等待协商结果写入 @p out；@p mode=ASYNC 时 @p out 可传 QOSA_NULL。
 */
typedef struct {
    qosa_ble_conn_t      conn;       /**< Connection handle. */
    qosa_uint16_t        tx_octets;  /**< [in]  Max TX payload octets to request. */
    qosa_uint16_t        tx_time;    /**< [in]  Max TX time (μs) to request. */
    qosa_ble_pse_mode_e  mode;       /**< [in]  @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC. */
    qosa_ble_pkt_size_t *out;        /**< [out] Negotiated pkt size (SYNC only; QOSA_NULL for ASYNC). */
} qosa_ble_pkt_size_exchange_t;
/** @brief Parameters for @ref qosa_ble_gap_get_link_features(). */
typedef struct {
    qosa_ble_conn_t            conn;  /**< Connection handle. */
    qosa_ble_link_feat_mode_e  mode;  /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC. */
    qosa_ble_link_feat_t      *out;   /**< [out] Filled on SYNC success; QOSA_NULL for ASYNC. */} qosa_ble_get_link_features_t;
/** @brief Parameters for @ref qosa_ble_gap_get_link_version(). */
typedef struct {
    qosa_ble_conn_t            conn;  /**< Connection handle. */
    qosa_ble_link_ver_mode_e   mode;  /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC. */
    qosa_ble_link_ver_t       *out;   /**< [out] Filled on SYNC success; QOSA_NULL for ASYNC. */
} qosa_ble_get_link_version_t;
/** @brief Parameters for @ref qosa_ble_gap_get_conn_phy(). */
typedef struct {
    qosa_ble_conn_t            conn;  /**< Connection handle. */
    qosa_ble_phy_query_mode_e  mode;  /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC. */
    qosa_ble_phy_t            *out;   /**< [out] Filled on SYNC success; QOSA_NULL for ASYNC. */
} qosa_ble_get_conn_phy_t;

/**
 * @brief MTU exchange parameters for @ref qosa_ble_mtu_exchange().
 */
typedef struct {
    qosa_ble_conn_t       conn;     /**< [in] Connection handle. */
    qosa_uint16_t         mtu;      /**< [in] Desired MTU; clamped to platform-supported range. */
    qosa_ble_mtu_mode_e   mode;     /**< [in] ASYNC or SYNC. */
    qosa_uint16_t         out_mtu;  /**< [out] Negotiated MTU (SYNC mode only). */
} qosa_ble_mtu_exchange_t;

/**
 * @brief Disconnect parameters for @ref qosa_ble_gap_disconnect().
 */
typedef struct {
    qosa_ble_conn_t       conn;   /**< Connection handle. */
    qosa_uint8_t          reason; /**< Disconnect reason code. */
    qosa_ble_disc_mode_e  mode;   /**< ASYNC or SYNC. */
} qosa_ble_disconnect_t;

typedef struct {
    qosa_uint8_t     filter_bf;          /**< Advertising data filter bitfield. */
    qosa_uint8_t     filter_evt_type;    /**< Advertising event type filter. */
    qosa_int8_t      filter_rssi;        /**< Minimum RSSI threshold (dBm). */
    qosa_ble_addr_t  filter_addr;        /**< Advertiser address filter. */
    qosa_uint8_t     filter_adv_data_len;/**< Length of advertising data filter. */
    const qosa_uint8_t *filter_adv_data; /**< Advertising data pattern to match. */
} qosa_ble_scan_filter_t;


/*===========================================================================
 * Security Config
 *==========================================================================*/

/**
 * @brief BLE I/O capability for the SMP pairing process.
 */
typedef enum {
    QOSA_BLE_IO_CAP_NONE          = 0,  /**< No I/O capability (used when io_cap is unconfigured). */
    QOSA_BLE_IO_CAP_DISPLAY_ONLY  = 1,  /**< Display only (can show a number). */
    QOSA_BLE_IO_CAP_DISPLAY_YESNO = 2,  /**< Display with yes/no buttons. */
    QOSA_BLE_IO_CAP_KEYBOARD_ONLY = 3,  /**< Keyboard only (can enter a number). */
    QOSA_BLE_IO_CAP_KEYBOARD_DISP = 4,  /**< Keyboard and display. */
    QOSA_BLE_IO_CAP_NO_IO         = 5,  /**< No input and no output (Just Works pairing). */
} qosa_ble_io_cap_e;

/**
 * @brief Security parameters for @ref qosa_ble_gap_set_sec_param().
 *
 * Configures the SMP pairing behaviour: local I/O capability, MITM
 * protection, LE Secure Connections, and bonding.  The combination of
 * @p io_cap, @p mitm and @p lesc determines the pairing method
 * (Just Works / Passkey Entry / Numeric Comparison).
 */
typedef struct {
    qosa_ble_io_cap_e io_cap;  /**< Local I/O capability (selects the pairing method). */
    qosa_bool_t mitm;  /**< QOSA_TRUE = require MITM(Man-In-The-Middle) protection (authenticated pairing). */
    qosa_bool_t lesc;  /**< QOSA_TRUE = use LE Secure Connections. */
    qosa_bool_t bond;  /**< QOSA_TRUE = store bonding information. */
    qosa_uint8_t key_dist;  /**< Key distribution flags (@ref qosa_ble_key_dist_e bitmask); 0 = platform default.\n
                                  Controls IRK/CSRK distribution during pairing. */
} qosa_ble_sec_param_t;

/**
 * @brief Pairing request parameters for @ref qosa_ble_gap_sec_pair().
 */
typedef struct {
    qosa_ble_conn_t           conn;      /**< Connection handle. */
    qosa_uint8_t              key_dist;  /**< Key distribution flags (@ref qosa_ble_key_dist_e bitmask); 0 = default. */
    qosa_ble_sec_pair_mode_e  mode;      /**< @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking). */
} qosa_ble_sec_pair_t;

/**
 * @brief Pairing response parameters for @ref qosa_ble_gap_sec_pair_rsp().
 */
typedef struct {
    qosa_ble_conn_t  conn;     /**< Connection handle. */
    qosa_bool_t      accept;   /**< QOSA_TRUE = accept pairing; QOSA_FALSE = reject. */
    qosa_uint8_t     key_dist; /**< Key distribution flags bitmask; 0 = no IRK/CSRK distribution. */
} qosa_ble_sec_pair_rsp_t;

/**
 * @brief Pre-shared LTK parameters for @ref qosa_ble_gap_sec_set_ltk().
 */
typedef struct {
    qosa_ble_conn_t   conn;           /**< Connection handle. */
    const qosa_uint8_t *ltk;          /**< 16-byte Long Term Key (little-endian). */
    qosa_bool_t       authenticated;  /**< QOSA_TRUE = LTK is authenticated (security level L4). */
} qosa_ble_sec_ltk_t;

/*===========================================================================
 * API Functions
 *==========================================================================*/

/**
 * @par Common parameter validation contract
 * Adapters must validate each non-bitmask input enum against its declared
 * members and each bitmask against its allowed bits before calling the native
 * stack. Reserved gaps, out-of-range values and unspecified zero sentinels
 * without a documented default return @ref QOSA_BLE_INVALID_PARAM_ERR; they
 * must not be silently treated as defaults. Defined empty bitmasks and existing
 * valid zero values (Public, Passive, ASYNC, etc.) retain their meanings.
 * Documented defaults must be resolved before checking parameter ranges and
 * combinations. Validate only fields applicable to the selected operation;
 * fields explicitly documented as ignored need not be configured.
 *
 * Valid selections unsupported by the platform return
 * @ref QOSA_BLE_NOT_SUPPORT_ERR. Timing fields use integer counts of the
 * documented Bluetooth SIG units; callers must not pass milliseconds unless
 * a field explicitly specifies milliseconds (for example RF test timeouts).
 */

/* --------------------------------------------------------------------------
 * Lifecycle
 * -------------------------------------------------------------------------- */

/**
 * @brief Initialize the BLE protocol stack and install the initial callback.
 *
 * This is a synchronous call — it blocks until the stack is fully ready
 * for operations.  When this function returns with @ref QOSA_BLE_SUCCESS, the
 * caller can proceed directly to register GATT databases or start
 * advertising without waiting for an asynchronous ready signal.
 *
 * A custom controller address must be loaded by its data owner and supplied
 * through @ref qosa_ble_cfg_t::default_addr before this call.
 *
 * @param cfg  Configuration (at minimum the event callback).  Must not be NULL.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: stack initialized and ready.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p cfg is NULL.
 *  - @ref QOSA_BLE_OPEN_REPEAT_ERR: stack is already initialized.
 *  - @ref QOSA_BLE_EXECUTE_ERR: low-level startup failed or timed out.
 */
qosa_ble_error_e qosa_ble_init(const qosa_ble_cfg_t *cfg);

/**
 * @brief Deinitialize the BLE protocol stack.
 *
 * @note  FR_306X BTDM does not expose gap_deinit / gap_stop; the BLE stack
 *        lifecycle is managed by hardware firmware.  This API always returns
 *        @ref QOSA_BLE_NOT_SUPPORT_ERR on this platform.
 *
 * @return
 *  - @ref QOSA_BLE_NOT_SUPPORT_ERR: feature is not supported on this platform.
 */
qosa_ble_error_e qosa_ble_deinit(void);

/**
 * @brief Replace the BLE event callback configuration at runtime.
 *
 * Pass a callback of NULL (or mask 0) to disable events.
 *
 * @param cfg  New callback configuration.  Must not be NULL.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: callback updated.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p cfg is NULL.
 */
qosa_ble_error_e qosa_ble_set_callback(const qosa_ble_cb_cfg_t *cfg);

/**
 * @brief Update the cached GAP device name while the BLE stack remains running.
 * @param name Device name bytes; copied by the adapter.
 * @param name_len Device name length, in the range 1 to QOSA_BLE_NAME_MAX_LEN.
 * @return QOSA_BLE_SUCCESS on success, otherwise a QOSA BLE error code.
 */
qosa_ble_error_e qosa_ble_gap_set_device_name(const qosa_uint8_t *name, qosa_uint8_t name_len);

/* --------------------------------------------------------------------------
 * Device Info
 * -------------------------------------------------------------------------- */

/**
 * @brief Query platform BLE capabilities.
 *
 * @param c  Output parameter; filled with capability flags and limits.
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p c is NULL.
 */
qosa_ble_error_e qosa_ble_get_cap(qosa_ble_cap_t *c);

/**
 * @brief Query current BLE run-time status.
 *
 * @param inf  Output parameter; filled with current state snapshot.
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p inf is NULL.
 */
qosa_ble_error_e qosa_ble_get_info(qosa_ble_info_t *inf);

/**
 * @brief Get the current local BLE device address.
 *
 * @param a  Output parameter; filled with current address.
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p a is NULL.
 */
qosa_ble_error_e qosa_ble_gap_get_mac_address(qosa_ble_addr_t *a);

/**
 * @brief 尝试修改当前平台的 BLE Controller 地址。
 *
 * 该接口不负责持久化地址。应用应在 @ref qosa_ble_init 的
 * @ref qosa_ble_cfg_t::default_addr 中提供已经由数据拥有者加载的地址。
 *
 * @param[in] addr 待尝试设置的本地地址；接口不负责保存该地址。
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_NOT_SUPPORT_ERR: 当前平台不支持运行期修改。
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p addr is NULL.
 */
qosa_ble_error_e qosa_ble_gap_set_mac_address(const qosa_ble_addr_t *addr);

/* --------------------------------------------------------------------------
 * GAP Advertising
 * -------------------------------------------------------------------------- */

/**
 * @brief Create and configure an advertising set with explicit error return.
 *
 * Wrapper around the low-level BTDM advertising API.  The advertising set
 * is NOT started automatically; call @ref qosa_ble_gap_adv_start() to begin
 * transmission.
 *
 * @param out_handle  Output: receives the advertising set handle on success.
 * @param adv         Advertising configuration; must not be NULL.
 * @return
 *  - @ref QOSA_BLE_SUCCESS on success.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p adv or @p out_handle is NULL.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: stack is not open.
 *  - @ref QOSA_BLE_NO_RESOURCE_ERR: all advertising slots are in use.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: invalid enum, channel mask, timing,
 *    address type or mode/PHY combination after documented defaults.
 *  - @ref QOSA_BLE_NOT_SUPPORT_ERR: a valid configuration is unsupported.
 */
qosa_ble_error_e qosa_ble_gap_adv_set(qosa_ble_adv_handle_t *out_handle, const qosa_ble_adv_t *adv);


/**
 * @brief Start advertising on the given set.
 *
 * Supports two modes via @ref qosa_ble_adv_op_mode_e:
 * - @ref QOSA_BLE_OP_MODE_SYNC  : blocks until advertising actually started
 * - @ref QOSA_BLE_OP_MODE_ASYNC : fire-and-forget; result via @ref QOSA_BLE_EVT_ADV_START
 *
 * @warning Using SYNC mode from within the BLE event callback (ble_evt_cb)
 *         will cause a DEADLOCK.  The callback runs in the BTDM host task
 *         context — blocking on the SYNC semaphore prevents the task from
 *         processing the response event that would release it.  Always use
 *         ASYNC mode (the default) when calling from ble_evt_cb.
 *
 *
 * @param handle  Advertising set handle from @ref qosa_ble_gap_adv_set().
 * @param mode    @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking).
 * @return
 *  - @ref QOSA_BLE_SUCCESS: start request accepted.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: stack is not open.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: @p handle is invalid or not configured.
 *  - @ref QOSA_BLE_BUSY_ERR: this advertising set is already running.
 *  - @ref QOSA_BLE_TIMEOUT_ERR: advertising start timed out (SYNC only).
 */
qosa_ble_error_e qosa_ble_gap_adv_start(qosa_ble_adv_handle_t handle,
                                    qosa_ble_adv_op_mode_e mode);

/**
 * @brief Stop advertising on the given set.
 *
 * Supports two modes via @ref qosa_ble_adv_op_mode_e:
 * - @ref QOSA_BLE_OP_MODE_SYNC  : blocks until advertising actually stopped
 * - @ref QOSA_BLE_OP_MODE_ASYNC : fire-and-forget; result via @ref QOSA_BLE_EVT_ADV_STOP
 *
 * @warning Using SYNC mode from within the BLE event callback (ble_evt_cb)
 *         will cause a DEADLOCK.  The callback runs in the BTDM host task
 *         context — blocking on the SYNC semaphore prevents the task from
 *         processing the response event that would release it.  Always use
 *         ASYNC mode (the default) when calling from ble_evt_cb.
 *
 *
 * @param handle  Advertising set handle from @ref qosa_ble_gap_adv_set().
 * @param mode    @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking).
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: stack is not open.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: @p handle is invalid.
 *  - @ref QOSA_BLE_TIMEOUT_ERR: advertising stop timed out (SYNC only).
 */
qosa_ble_error_e qosa_ble_gap_adv_stop(qosa_ble_adv_handle_t handle,
                                   qosa_ble_adv_op_mode_e mode);

/**
 * @brief Delete an advertising set and release its resources.
 *
 * Stops advertising first if it is currently running.  After this call the
 * handle is invalidated and must not be reused.
 *
 * @param handle  Advertising set handle from @ref qosa_ble_gap_adv_set().
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: stack is not open.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: @p handle is invalid.
 */
qosa_ble_error_e qosa_ble_gap_adv_delete(qosa_ble_adv_handle_t handle);

/**
 * @brief Dynamically update periodic advertising data during runtime.
 *
 * New data takes effect from the next periodic advertising event; no need
 * to stop/restart advertising.  Only meaningful when the advertising set's
 * mode is Periodic (@ref QOSA_BLE_ADV_MODE_PER_ADV_UNDIRECT or
 * @ref QOSA_BLE_ADV_MODE_PER_ADV_DIRECT).
 *
 * @param handle  Advertising set handle from @ref qosa_ble_gap_adv_set().
 * @param data    New periodic advertising data; must not be NULL. Max 255 bytes.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: data accepted by the controller.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p data or data->data is NULL.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: stack is not open.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: @p handle is invalid.
 *  - @ref QOSA_BLE_BUSY_ERR: advertising is not running or not in Periodic mode.
 */
qosa_ble_error_e qosa_ble_gap_per_adv_data_set(qosa_ble_adv_handle_t handle, const qosa_ble_data_t *data);

/**
 * @brief Query the current state of an advertising set.
 *
 * Returns the advertising activity state: NONE for invalid handles,
 * IDLE for configured-but-not-started, WORKING for actively transmitting.
 *
 * @param handle  Advertising set handle from @ref qosa_ble_gap_adv_set().
 * @return Current state (@ref qosa_ble_adv_state_e).
 */
qosa_ble_adv_state_e qosa_ble_gap_adv_get_state(qosa_ble_adv_handle_t handle);
/**
 * @brief Get the platform activity ID for an advertising handle.
 *
 * Returns the internal act_id assigned by the platform.  Useful for
 * correlating advertising events in multi-adv scenarios.
 *
 * @param handle  Advertising set handle from @ref qosa_ble_gap_adv_set().
 * @return act_id (0–255), or 0xFF on invalid handle.
 */
qosa_uint8_t qosa_ble_gap_adv_get_act_id(qosa_ble_adv_handle_t handle);
/**
 * @brief Enable or disable fast advertising mode.
 *
 * Fast advertising shortens the advertising interval for quicker discovery
 * during initial pairing or commissioning.  Call before starting advertising.
 *
 * @param enable  QOSA_TRUE = fast mode; QOSA_FALSE = normal interval.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: mode updated.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: enable is not QOSA_TRUE or QOSA_FALSE.
 *  - @ref QOSA_BLE_NOT_SUPPORT_ERR: platform does not support this mode.
 *  - Other @ref qosa_ble_error_e values on failure.
 */
qosa_ble_error_e qosa_ble_gap_set_fast_adv(qosa_bool_t enable);
/**
 * @brief Enable or disable fast scanning mode.
 *
 * Fast scanning shortens the scan interval for quicker peripheral discovery.
 * Call before starting scanning.
 *
 * @param enable  QOSA_TRUE = fast mode; QOSA_FALSE = normal interval.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: mode updated.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: enable is not QOSA_TRUE or QOSA_FALSE.
 *  - @ref QOSA_BLE_NOT_SUPPORT_ERR: platform does not support this mode.
 *  - Other @ref qosa_ble_error_e values on failure.
 */
qosa_ble_error_e qosa_ble_gap_set_fast_scan(qosa_bool_t enable);

/* --------------------------------------------------------------------------
 * GAP Periodic Advertising Synchronization (Scanner-side)
 * -------------------------------------------------------------------------- */

/**
 * @brief Start periodic advertising synchronization (Scanner role).
 *
 * Begins listening for periodic advertising from a remote advertiser.
 * Synchronization events are reported via @ref QOSA_BLE_EVT_PER_SYNC_START,
 * @ref QOSA_BLE_EVT_PER_SYNC_ESTABLISHED, etc.
 *
 * @param param  Synchronization parameters; must not be NULL.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: sync request accepted.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p param is NULL.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: stack is not open.
 */
qosa_ble_error_e qosa_ble_gap_per_sync_start(const qosa_ble_per_sync_param_t *param);

/**
 * @brief Stop periodic advertising synchronization.
 *
 * Stop result is reported via @ref QOSA_BLE_EVT_PER_SYNC_END.
 *
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: stack is not open.
 */
qosa_ble_error_e qosa_ble_gap_per_sync_stop(void);

/**
 * @brief Control periodic advertising report reception (enable/disable).
 *
 * Control completion is reported via @ref QOSA_BLE_EVT_PER_SYNC_CTRL_CMP.
 *
 * @param enable  QOSA_TRUE = enable reports; QOSA_FALSE = disable.

 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: stack is not open.
 */
qosa_ble_error_e qosa_ble_gap_per_sync_ctrl(qosa_bool_t enable);

/**
 * @brief Transfer periodic advertising sync information to a connected peer (PAST).
 *
 * Transfer completion is reported via @ref QOSA_BLE_EVT_PER_ADV_SYNC_TRANS_CMP.
 *
 * @param conn       Connection handle to the peer receiving the sync info.
 * @param adv_handle  Local advertising set handle (for local periodic adv),
 *                    or @ref QOSA_BLE_INVALID_ADV_HANDLE for sync-from-remote.
 * @param serv_data   Service data for the peer.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: transfer request accepted.
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 */
qosa_ble_error_e qosa_ble_gap_per_adv_sync_trans(const qosa_ble_per_adv_sync_trans_t *p);

/**
 * @brief Add a device to the Periodic Advertiser List.
 *
 * Required for Selective Sync (@ref QOSA_BLE_PER_SYNC_TYPE_SEL).
 * Completion is reported via @ref QOSA_BLE_EVT_PER_ADV_LIST_ADDED.
 *
 * @param entry  PAL entry (address + advertising SID); must not be NULL.
 * @return @ref QOSA_BLE_SUCCESS: request sent.
 * @note  FR_306X: PAL is integrated into gap_per_sync_start(); returns NOT_SUPPORT.
 */
qosa_ble_error_e qosa_ble_gap_per_adv_list_add(const qosa_ble_pal_entry_t *entry);
/**
 * @brief Remove a device from the Periodic Advertiser List.
 *
 * Completion is reported via @ref QOSA_BLE_EVT_PER_ADV_LIST_REMOVED.
 *
 * @param addr    Device address to remove.
 * @param adv_sid Advertising SID.
 * @return @ref QOSA_BLE_SUCCESS: request sent.
 */
qosa_ble_error_e qosa_ble_gap_per_adv_list_remove(const qosa_ble_addr_t *addr, qosa_uint8_t adv_sid);
/**
 * @brief Clear the entire Periodic Advertiser List.
 *
 * Completion is reported via @ref QOSA_BLE_EVT_PER_ADV_LIST_CLEARED.
 *
 * @return @ref QOSA_BLE_SUCCESS: request sent.
 */
qosa_ble_error_e qosa_ble_gap_per_adv_list_clear(void);

/* --------------------------------------------------------------------------
 * GAP Scanning
 * -------------------------------------------------------------------------- */

/**
 * @brief Start BLE scanning.
 *
 * Scan start is reported via @ref QOSA_BLE_EVT_SCAN_START; each advertising
 * report arrives as @ref QOSA_BLE_EVT_SCAN_REPORT; stop is reported via
 * @ref QOSA_BLE_EVT_SCAN_STOP.
 *
 * @param scan  Scan parameters; must not be NULL.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: start request accepted.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p scan is NULL.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: stack is not open.
 *  - @ref QOSA_BLE_BUSY_ERR: scanning is already running.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: invalid type/mode/PHY, duration,
 *    interval/window range, or window > interval after defaults.
 *  - @ref QOSA_BLE_NOT_SUPPORT_ERR: the selected PHY or feature is unsupported.
 */
qosa_ble_error_e qosa_ble_gap_scan_start(const qosa_ble_scan_t *scan);

/**
 * @brief Stop BLE scanning.
 *
 * Supports two modes via @ref qosa_ble_scan_op_mode_e:
 * - @ref QOSA_BLE_OP_MODE_SYNC  : blocks until scanning actually stopped
 * - @ref QOSA_BLE_OP_MODE_ASYNC : fire-and-forget; result via @ref QOSA_BLE_EVT_SCAN_STOP
 *
 * @warning Using SYNC mode from within the BLE event callback (ble_evt_cb)
 *         will cause a DEADLOCK.  The callback runs in the BTDM host task
 *         context — blocking on the SYNC semaphore prevents the task from
 *         processing the response event that would release it.  Always use
 *         ASYNC mode (the default) when calling from ble_evt_cb.
 *
 *
 * @param mode  @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking).
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: stack is not open.
 *  - @ref QOSA_BLE_TIMEOUT_ERR: scan stop timed out (SYNC only).
 */
qosa_ble_error_e qosa_ble_gap_scan_stop(qosa_ble_scan_op_mode_e mode);

/**
 * @brief Add a hardware-level scan filter.
 *
 * Advertising reports that do not match the filter criteria are silently dropped
 * by the controller, reducing host wake-ups and power consumption.
 * Must be called before starting scanning.
 *
 * @param filter  Filter criteria (address, RSSI, event type, AD data); must not be NULL.
 * @return @ref QOSA_BLE_SUCCESS: filter added.
 */
qosa_ble_error_e qosa_ble_gap_scan_filter_add(const qosa_ble_scan_filter_t *filter);
/**
 * @brief Remove a previously added scan filter.
 *
 * @param filter  Must match the filter passed to @ref qosa_ble_gap_scan_filter_add().
 * @return @ref QOSA_BLE_SUCCESS: filter removed.
 */
qosa_ble_error_e qosa_ble_gap_scan_filter_remove(const qosa_ble_scan_filter_t *filter);

/* --------------------------------------------------------------------------
 * White List (Filter Accept List)
 * -------------------------------------------------------------------------- */

/**
 * @brief Add one or more devices to the link-layer Filter Accept List (White List).
 *
 * The white list holds up to @ref QOSA_BLE_WHITELIST_MAX_DEVICES device
 * addresses.  Once added, the link-layer advertising / scanner / initiator
 * filter policy can use this list to silently ignore packets from devices
 * not in the list (Vol 6, Part B, §4.4.2.4 / §4.4.3.2 / §4.4.5).
 *
 * For bonded devices that use a Resolvable Private Address (RPA), add the
 * Identity Address to the white list AND register the IRK in the Resolving
 * List so the Controller can resolve the RPA.
 *
 * The call submits all @p addrs in one HCI command batch.  Each entry must
 * be @ref QOSA_BLE_ADDR_PUBLIC or @ref QOSA_BLE_ADDR_RANDOM_STATIC;
 * all-zero and private addresses are rejected.
 *
 * @param addrs  Array of device addresses to add; must not be NULL.
 * @param count  Number of entries in @p addrs (1 .. @ref QOSA_BLE_WHITELIST_MAX_DEVICES).
 * @return
 *  - @ref QOSA_BLE_SUCCESS: all addresses accepted by the controller.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p addrs is NULL.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: BLE stack is not initialized.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: count is 0 or exceeds max, or any address
 *    type / value is invalid.
 *  - @ref QOSA_BLE_NO_RESOURCE_ERR: white list is full.
 */
qosa_ble_error_e qosa_ble_gap_whitelist_add(const qosa_ble_addr_t *addrs, qosa_uint8_t count);

/**
 * @brief Remove devices from the link-layer Filter Accept List (White List),
 *        or clear the entire list.
 *
 * When @p count > 0, removes the specific addresses in @p addrs from the
 * white list.  Removing an address that is not in the list is idempotent —
 * it does not cause an error.
 *
 * When @p count == 0, @p addrs is ignored (may be NULL) and ALL devices
 * currently in the white list are removed in one operation.
 *
 * @param addrs  Array of device addresses to remove; ignored when count == 0.
 * @param count  Number of entries (0 .. @ref QOSA_BLE_WHITELIST_MAX_DEVICES).
 *               0 = clear the entire white list.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: operation completed.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: count > 0 and @p addrs is NULL.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: BLE stack is not initialized.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: count exceeds max, or any address type
 *    is invalid (PUBLIC or RANDOM_STATIC only).
 */
qosa_ble_error_e qosa_ble_gap_whitelist_remove(const qosa_ble_addr_t *addrs, qosa_uint8_t count);

/**
 * @brief Add a device to the Resolving Address List for RPA resolution.
 *
 * Registers a peer's identity address and IRK so the Controller can resolve
 * its Resolvable Private Address (RPA) for privacy-enabled reconnection.
 * Each entry consumes one RAL slot (platform-dependent, typically 1–8).
 *
 * @param entry  RAL entry (address + 128-bit IRK); must not be NULL.
 * @return @ref QOSA_BLE_SUCCESS: request sent.
 */
qosa_ble_error_e qosa_ble_gap_ral_add(const qosa_ble_ral_entry_t *entry);
/**
 * @brief Remove a device from the Resolving Address List.
 *
 * @param addr  Peer identity address to remove.
 * @return @ref QOSA_BLE_SUCCESS: request sent.
 * @note  FR_306X: standalone RAL remove not available; returns NOT_SUPPORT.
 */
qosa_ble_error_e qosa_ble_gap_ral_remove(const qosa_ble_addr_t *addr);

/* --------------------------------------------------------------------------
 * Connection
 * -------------------------------------------------------------------------- */

/**
 * @brief Initiate a BLE connection as Central.
 *
 * Supports two modes via @ref qosa_ble_connect_mode_e:
 * - @ref QOSA_BLE_OP_MODE_SYNC  : blocks until connection established or timeout
 * - @ref QOSA_BLE_OP_MODE_ASYNC : fire-and-forget; result via @ref QOSA_BLE_EVT_CONN
 *
 * @warning Using SYNC mode from within the BLE event callback (ble_evt_cb)
 *         will cause a DEADLOCK.  The callback runs in the BTDM host task
 *         context — blocking on the SYNC semaphore prevents the task from
 *         processing the response event that would release it.  Always use
 *         ASYNC mode (the default) when calling from ble_evt_cb.
 *
 *
 * A pending connection attempt can be cancelled with @ref qosa_ble_gap_connect_cancel().
 *
 * @param[in]  cfg       Connection parameters; mode field selects sync/async.
 * @param[out] out_conn  Output connection handle (SYNC mode only; may be QOSA_NULL for ASYNC).
 * @return
 *  - @ref QOSA_BLE_SUCCESS: connection established (SYNC) or attempt started (ASYNC).
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p cfg is NULL.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: stack is not open.
 *  - @ref QOSA_BLE_BUSY_ERR: a connection attempt is already in progress.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: invalid address type, mode, PHY
 *    or connection timing; see @ref qosa_ble_conn_param_t.
 *  - @ref QOSA_BLE_NOT_SUPPORT_ERR: a valid selection is unsupported.
 *  - @ref QOSA_BLE_TIMEOUT_ERR: connection timed out (SYNC only).
 */
qosa_ble_error_e qosa_ble_gap_connect(const qosa_ble_conn_cfg_t *cfg,
                                  qosa_ble_conn_t *out_conn);

/**
 * @brief Cancel an in-progress Central connection attempt.
 *
 * Has no effect on already-established connections.
 *
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_gap_connect_cancel(void);

/* --------------------------------------------------------------------------
 * Disconnect Reason Codes
 * -------------------------------------------------------------------------- */

/**
 * @brief BLE disconnect reason codes — mirror Bluetooth HCI error codes
 *        (BTDM BEC_* values) for direct pass-through.
 *
 * Passed to @ref qosa_ble_gap_disconnect() to specify the reason sent to the peer;
 * received in @ref qosa_ble_disc_t::reason on @ref QOSA_BLE_EVT_DISC.
 */
#define QOSA_BLE_DISC_REASON_TIMEOUT        (0x08U) /**< Connection Timeout. */
#define QOSA_BLE_DISC_REASON_USER           (0x13U) /**< Remote User Terminated Connection (default). */
#define QOSA_BLE_DISC_REASON_LOW_RESOURCES  (0x14U) /**< Remote Device Terminated — Low Resources. */
#define QOSA_BLE_DISC_REASON_POWER_OFF      (0x15U) /**< Remote Device Terminated — Power Off. */
#define QOSA_BLE_DISC_REASON_LOCAL          (0x16U) /**< Terminated by Local Host. */

/**
 * @brief Disconnect an active BLE connection (Central or Peripheral side).
 *
 * Supports two modes via @ref qosa_ble_disc_mode_e:
 * - @ref QOSA_BLE_OP_MODE_SYNC  : blocks until disconnection confirmed
 * - @ref QOSA_BLE_OP_MODE_ASYNC : fire-and-forget; result via @ref QOSA_BLE_EVT_DISC
 *
 * @warning Using SYNC mode from within the BLE event callback (ble_evt_cb)
 *         will cause a DEADLOCK.  The callback runs in the BTDM host task
 *         context — blocking on the SYNC semaphore prevents the task from
 *         processing the response event that would release it.  Always use
 *         ASYNC mode (the default) when calling from ble_evt_cb.
 *
 *
 * The @p reason code is sent to the peer via the LL_TERMINATE_IND PDU
 * and mirrored in @ref qosa_ble_disc_t::reason on the receiving side.
 *
 * @param conn    Connection handle from @ref QOSA_BLE_EVT_CONN.
 * @param reason  Disconnect reason code (@ref QOSA_BLE_DISC_REASON_USER,
 *                @ref QOSA_BLE_DISC_REASON_LOCAL, etc.) — maps directly
 *                to Bluetooth HCI error codes.  Pass 0 to use the platform
 *                default (@ref QOSA_BLE_DISC_REASON_USER, 0x13).
 * @param mode    @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking).
 * @return
 *  - @ref QOSA_BLE_SUCCESS: disconnect request sent (ASYNC) or disconnection confirmed (SYNC).
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid or stale connection handle.
 *  - @ref QOSA_BLE_TIMEOUT_ERR: disconnect timed out (SYNC only).
 */
qosa_ble_error_e qosa_ble_gap_disconnect(const qosa_ble_disconnect_t *p);

/* --------------------------------------------------------------------------
 * Connection Parameters
 * -------------------------------------------------------------------------- */

/**
 * @brief Request a connection parameter update.
 *
 * Applied parameters are reported via @ref QOSA_BLE_EVT_PARAM; rejection is
 * reported via @ref QOSA_BLE_EVT_PARAM_REJECT.
 *
 * @param conn  Connection handle.
 * @param p     Desired parameters; must not be NULL.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: update request sent.
 *  - @ref QOSA_BLE_EXECUTE_ERR: platform rejected the request synchronously.
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p p is NULL.
 */
qosa_ble_error_e qosa_ble_gap_conn_param_update(qosa_ble_conn_t conn, const qosa_ble_conn_param_t *p);

/**
 * @brief Accept or reject a peer-initiated connection parameter request.
 *
 * Call this in response to a @ref QOSA_BLE_EVT_PARAM event with
 * @ref qosa_ble_param_upd_t::is_req == QOSA_TRUE.
 *
 * @param conn    Connection handle.
 * @param accept  QOSA_TRUE to accept, QOSA_FALSE to reject.
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_EXECUTE_ERR: platform failed to submit the response.
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 */
qosa_ble_error_e qosa_ble_gap_conn_param_rsp(qosa_ble_conn_t conn, qosa_bool_t accept);

/**
 * @brief Get comprehensive connection information in a single call.
 *
 * Returns role, peer address, interval, latency, timeout, PHY, MTU,
 * and security state.  Replaces the old @c qosa_ble_get_conn_role()
 * and @c qosa_ble_get_conn_status() — use @c out->role or the return
 * value for the same purpose.  MTU/PHY values are last-known and may
 * be stale if no prior query was made.
 *
 * @param conn  Connection handle.
 * @param out   Output: connection snapshot.
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_gap_get_conn_info(qosa_ble_conn_t conn, qosa_ble_conn_snapshot_t *out);

/**
 * @brief Respond to a peer's Slave Preferred Connection Parameters request.
 *
 * Call in response to @ref QOSA_BLE_EVT_SLAVE_PREF_PARAM.
 *
 * @param conn          Connection handle.
 * @param con_intv_min  Preferred minimum interval (1.25 ms units).
 * @param con_intv_max  Preferred maximum interval (1.25 ms units).
 * @param slave_latency Preferred slave latency.
 * @param conn_timeout  Preferred supervision timeout (10 ms units).
 * @return @ref QOSA_BLE_SUCCESS: response sent.
 */
qosa_ble_error_e qosa_ble_gap_slave_pref_param_rsp(const qosa_ble_conn_pref_param_t *p);

/* --------------------------------------------------------------------------
 * MTU
 * -------------------------------------------------------------------------- */

/**
 * @brief Initiate an ATT MTU exchange.
 *
 * Supports two modes via @ref qosa_ble_mtu_mode_e:
 * - @ref QOSA_BLE_OP_MODE_SYNC  : blocks until MTU negotiated or timeout
 * - @ref QOSA_BLE_OP_MODE_ASYNC : fire-and-forget; result via @ref QOSA_BLE_EVT_MTU
 *
 * @warning Using SYNC mode from within the BLE event callback (ble_evt_cb)
 *         will cause a DEADLOCK.  The callback runs in the BTDM host task
 *         context — blocking on the SYNC semaphore prevents the task from
 *         processing the response event that would release it.  Always use
 *         ASYNC mode (the default) when calling from ble_evt_cb.
 *
 *
 * @param[in]  conn     Connection handle.
 * @param[in]  mtu      Desired MTU; clamped to platform-supported range.
 * @param[in]  mode     @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking).
 * @param[out] out_mtu  Output negotiated MTU (SYNC mode only; may be QOSA_NULL for ASYNC).
 * @return
 *  - @ref QOSA_BLE_SUCCESS: exchange request sent (ASYNC) or MTU negotiated (SYNC).
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 *  - @ref QOSA_BLE_TIMEOUT_ERR: MTU exchange timed out (SYNC only).
 */
qosa_ble_error_e qosa_ble_mtu_exchange(qosa_ble_mtu_exchange_t *p);

/**
 * @brief Query the current ATT MTU synchronously without initiating an MTU exchange.
 *
 * Returns the already-negotiated MTU value.  Unlike @ref qosa_ble_mtu_exchange(),
 * this does NOT trigger a new MTU procedure.
 *
 * @param conn     Connection handle.
 * @param out_mtu  Output: current ATT MTU (23–517).
 * @return @ref QOSA_BLE_SUCCESS: MTU retrieved.
 */
qosa_ble_error_e qosa_ble_get_mtu(qosa_ble_conn_t conn, qosa_uint16_t *out_mtu);

/* --------------------------------------------------------------------------
 * GATT Server
 * -------------------------------------------------------------------------- */

/**
 * @brief Register a static GATT Server database synchronously.
 *
 * The database (and the attribute array it points to) must remain valid
 * for the lifetime of the application — the stack references it directly.
 *
 * This is a synchronous call — it blocks until the GATT profile has been
 * fully registered with the BTDM stack (GATT_EVT_PROFILE_ADDED received).
 * On success, the caller can proceed directly to advertising.
 *
 * Call after @ref qosa_ble_init() returns successfully.
 *
 * @param db  Database descriptor; must not be NULL.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: database registered successfully.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p db, db->attrs, or db->count is NULL / zero.
 *  - @ref QOSA_BLE_EXECUTE_ERR: registration failed or timed out.
 */
qosa_ble_error_e qosa_ble_gatts_set(const qosa_ble_db_t *db);

/**
 * @brief Register one GATT service (with characteristics and descriptors),
 *        optionally with a per-service GATT event callback.
 *
 * This call waits for the BTDM profile-registration result. It may be called
 * multiple times to register multiple services.
 *
 * @param cfg Service configuration; must not be NULL.
 * @param[out] svc_id Vendor service ID used for later deletion; must not be NULL.
 * @return QOSA_BLE_SUCCESS after registration, otherwise a QOSA BLE error code.
 */
qosa_ble_error_e qosa_ble_gatts_add_service(const qosa_ble_gatts_svc_cfg_t *cfg,
                                            qosa_uint8_t *svc_id);

/**
 * @brief Respond to a @ref QOSA_BLE_EVT_GATTS_READ event.
 *
 * @param rsp  Response parameters (conn, attr_id from the read request).
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_gatts_read_rsp(const qosa_ble_read_rsp_t *rsp);

/**
 * @brief Respond to a @ref QOSA_BLE_EVT_GATTS_WRITE event when
 *        @ref qosa_ble_write_req_t::need_rsp is QOSA_TRUE.
 *
 * @param rsp  Response parameters (conn, attr_id from the write request).
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_gatts_write_rsp(const qosa_ble_write_rsp_t *rsp);

/**
 * @brief Send a notification or indication from a local characteristic.
 *
 * Completion is reported via @ref QOSA_BLE_EVT_GATTS_SENT.
 *
 * @param p  Send parameters; @p value.data must not be NULL.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: send queued.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p p or p->value.data is NULL,
 *    or p->value.len is 0.
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: @p attr_id not found in database.
 */
qosa_ble_error_e qosa_ble_gatts_send(const qosa_ble_send_t *p);

/**
 * @brief Send a Service Changed Indication to notify peer(s) of GATT database changes.
 *
 * The peer should perform service re-discovery upon receiving this indication.
 * The local device must have registered the Service Changed characteristic (0x2A05)
 * in its GATT database.
 *
 * @param p  Service Changed parameters; must not be NULL.
 * @return @ref QOSA_BLE_SUCCESS: indication queued.
 */
qosa_ble_error_e qosa_ble_gatts_svc_changed_ind(const qosa_ble_svc_changed_t *p);
/**
 * @brief Delete a user-registered GATT service at runtime.
 *
 * The service must not be in use by any active connection.
 * Consider sending @ref qosa_ble_gatts_svc_changed_ind() before deletion
 * if connected devices have cached the service layout.
 *
 * @param svc_id  Service ID returned by @ref qosa_ble_gatts_add_service().
 * @return @ref QOSA_BLE_SUCCESS: service deleted.
 */
qosa_ble_error_e qosa_ble_gatts_delete_service(qosa_uint8_t svc_id);
/**
 * @brief Change a GATT attribute's UUID or permissions at runtime.
 *
 * Automatically sends a Service Changed Indication (0x2A05) to connected
 * peers with the CCCD enabled.  The underlying attribute table must be non-const.
 *
 * @param p  Attribute info change parameters; must not be NULL.
 * @return @ref QOSA_BLE_SUCCESS: change accepted.
 */
qosa_ble_error_e qosa_ble_gatts_att_info_change(const qosa_ble_gatts_att_info_t *p);
/**
 * @brief Query the ATT handle range of a local GATT service.
 *
 * Returns the start and end handles assigned by the stack during registration.
 * Useful for constructing Service Changed Indication ranges.
 *
 * @param p  [in/out] Query parameters; @p p->start_hdl and @p p->end_hdl are filled on success.
 *            Must not be NULL.
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_gatts_get_svc_hdl(qosa_ble_gatts_svc_hdl_t *p);

/* --------------------------------------------------------------------------
 * GATT Client
 * -------------------------------------------------------------------------- */
/**
 * @brief Register a GATT client to receive GATT events (discovery, read,
 *        write, notify/indicate).
 *
 * Must be called after @ref qosa_ble_init() returns successfully, typically
 * in the application task's context.  The registered client enables the
 * platform adapter to deliver @ref QOSA_BLE_EVT_GATTC_SVC_DISC,
 * @ref QOSA_BLE_EVT_GATTC_CHAR_DISC, @ref QOSA_BLE_EVT_GATTC_READ,
 * @ref QOSA_BLE_EVT_GATTC_NOTIFY, @ref QOSA_BLE_EVT_GATTC_INDICATE, and
 * related GATT Client events.
 *
 * @return
 *  - @ref QOSA_BLE_SUCCESS: client registered successfully.
 *  - @ref QOSA_BLE_NOT_OPEN_ERR: BLE stack is not open or not ready.
 */
qosa_ble_error_e qosa_ble_gatt_add_client(void);


/**
 * @brief Discover remote GATT services, characteristics, or descriptors.
 *
 * The @p type field selects the discovery scope (@ref qosa_ble_gattc_discover_type_e):
 * - @ref QOSA_BLE_GATTC_DISCOVER_ALL  — results via @ref QOSA_BLE_EVT_GATTC_SVC_DISC
 *   (@ref qosa_ble_gattc_svc_info_t) then @ref QOSA_BLE_EVT_GATTC_CHAR_DISC
 *   (@ref qosa_ble_gattc_char_info_t).
 * - @ref QOSA_BLE_GATTC_DISCOVER_SVC  — results via @ref QOSA_BLE_EVT_GATTC_SVC_DISC.
 * - @ref QOSA_BLE_GATTC_DISCOVER_CHAR — results via @ref QOSA_BLE_EVT_GATTC_CHAR_DISC.
 * - @ref QOSA_BLE_GATTC_DISCOVER_DESC — results via @ref QOSA_BLE_EVT_GATTC_DESC_DISC
 *   (@ref qosa_ble_gattc_desc_info_t).
 *
 * @param p  Discovery parameters; must not be NULL.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: discovery started.
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 */
qosa_ble_error_e qosa_ble_gattc_discover(const qosa_ble_gattc_discover_t *p);

/**
* @brief Read a remote GATT attribute by handle.
*
* Supports two modes via @ref qosa_ble_gattc_read_mode_e:
* - @ref QOSA_BLE_OP_MODE_SYNC  : blocks until data read or timeout; result in @p out_value
* - @ref QOSA_BLE_OP_MODE_ASYNC : fire-and-forget; result via @ref QOSA_BLE_EVT_GATTC_READ
*
* @warning Using SYNC mode from within the BLE event callback (ble_evt_cb)
*         will cause a DEADLOCK.  The callback runs in the BTDM host task
*         context — blocking on the SYNC semaphore prevents the task from
*         processing the response event that would release it.  Always use
*         ASYNC mode (the default) when calling from ble_evt_cb.
*
*
* @param[in]  p         Read parameters; mode field selects sync/async.
* @param[out] out_value Output data buffer (SYNC mode only; may be QOSA_NULL for ASYNC).
*                       Caller provides the buffer (.data pointer, .len = capacity);
*                       HAL fills .len with actual bytes read on success.
* @return
*  - @ref QOSA_BLE_SUCCESS: read request sent (ASYNC) or data available (SYNC).
*  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
*  - @ref QOSA_BLE_TIMEOUT_ERR: read timed out (SYNC only).
*/
qosa_ble_error_e qosa_ble_gattc_read(const qosa_ble_gattc_read_t *p,
                                 qosa_ble_data_t *out_value);

/**
* @brief Write a remote GATT attribute by handle.
*
* The write response is delivered asynchronously via
* @ref QOSA_BLE_EVT_GATTC_WRITE (@ref qosa_ble_gattc_write_info_t).
*
* @param p  Write parameters; must not be NULL.
* @return
*  - @ref QOSA_BLE_SUCCESS: write request sent.
*  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
*/
qosa_ble_error_e qosa_ble_gattc_write(const qosa_ble_gatt_write_t *p);

/**
* @brief Subscribe to notifications or indications on a remote characteristic.
*
* The subscription result is platform-defined; incoming notifications are
* reported via @ref QOSA_BLE_EVT_GATTC_NOTIFY, indications via
* @ref QOSA_BLE_EVT_GATTC_INDICATE.
*
* @p handle is the remote characteristic value handle. If a platform does not
* automatically write the CCCD, discover descriptor 0x2902 and write it with
* @ref qosa_ble_gattc_write().
*
* @param p  Subscription parameters; must not be NULL.
* @return
*  - @ref QOSA_BLE_SUCCESS: subscription request sent.
*  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
*/
qosa_ble_error_e qosa_ble_gattc_subscribe(const qosa_ble_subscribe_t *p);

/**
* @brief Write to a remote GATT attribute without waiting for a response.
*
* Issues an ATT Write Command (not Write Request).  There is no response
* event — the call is fire-and-forget.  The peer's attribute must have the
* Write Without Response property.
*
* @param p  Write command parameters; must not be NULL.
* @return
*  - @ref QOSA_BLE_SUCCESS: command queued.
*  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
*/
qosa_ble_error_e qosa_ble_gattc_write_cmd(const qosa_ble_gattc_write_cmd_t *p);

/**
 * @brief Read a remote GATT attribute by UUID within a handle range.
 *
 * Unlike @ref qosa_ble_gattc_read() which requires a known handle, this searches
 * the handle range and returns the first attribute matching @p uuid.
 *
 * Supports two modes via @ref qosa_ble_gattc_read_mode_e (field in @p p->mode):
 * - @ref QOSA_BLE_OP_MODE_SYNC  : blocks until data read or timeout; result in @p out_value
 * - @ref QOSA_BLE_OP_MODE_ASYNC : fire-and-forget; result via @ref QOSA_BLE_EVT_GATTC_READ_UUID
 *
 * @warning Using SYNC mode from within the BLE event callback (ble_evt_cb)
 *         will cause a DEADLOCK.  The callback runs in the BTDM host task
 *         context — blocking on the SYNC semaphore prevents the task from
 *         processing the response event that would release it.  Always use
 *         ASYNC mode (the default) when calling from ble_evt_cb.
 *
 *
 * @param[in]  p         Search parameters; mode field selects sync/async.
 * @param[out] out_value Output data buffer (SYNC mode only; may be QOSA_NULL for ASYNC).
 * @return @ref QOSA_BLE_SUCCESS: request queued.
 */
qosa_ble_error_e qosa_ble_gattc_read_by_uuid(const qosa_ble_gattc_read_uuid_t *p,
                                              qosa_ble_data_t *out_value);
/**
 * @brief Unsubscribe from notifications/indications on a remote characteristic.
 *
 * Writes 0x0000 to the CCCD descriptor to disable peer-initiated updates.
 * There is no response event — the call is fire-and-forget.
 *
 * @param p  Unsubscribe parameters; must not be NULL.
 * @return @ref QOSA_BLE_SUCCESS: command queued.
 */
qosa_ble_error_e qosa_ble_gattc_unsubscribe(const qosa_ble_gattc_unsubscribe_t *p);
/**
 * @brief Read multiple remote GATT attributes in a single request.
 *
 * Each attribute must have a known fixed size.  Total response data must fit
 * within the current ATT MTU minus 1 byte.
 *
 * Supports two modes via @ref qosa_ble_gattc_read_mode_e (field in @p p->mode):
 * - @ref QOSA_BLE_OP_MODE_SYNC  : blocks until data read or timeout; result in @p out_value
 * - @ref QOSA_BLE_OP_MODE_ASYNC : fire-and-forget; result via @ref QOSA_BLE_EVT_GATTC_READ
 *
 * @warning Using SYNC mode from within the BLE event callback (ble_evt_cb)
 *         will cause a DEADLOCK.  The callback runs in the BTDM host task
 *         context — blocking on the SYNC semaphore prevents the task from
 *         processing the response event that would release it.  Always use
 *         ASYNC mode (the default) when calling from ble_evt_cb.
 *
 *
 * @param[in]  p         Read-multiple parameters; mode field selects sync/async.
 * @param[out] out_value Output data buffer (SYNC mode only; may be QOSA_NULL for ASYNC).
 * @return @ref QOSA_BLE_SUCCESS: request sent (ASYNC) or data available (SYNC).
 */
qosa_ble_error_e qosa_ble_gattc_read_multiple(const qosa_ble_gattc_read_multi_t *p,
                                               qosa_ble_data_t *out_value);
/**
 * @brief Register for GATT Client notifications/indications in a handle range.
 *
 * After registration, notifications and indications within the specified range
 * are forwarded to the application callback via @ref QOSA_BLE_EVT_GATTC_NOTIFY
 * and @ref QOSA_BLE_EVT_GATTC_INDICATE.
 *
 * @param p  Registration parameters; must not be NULL.
 * @return @ref QOSA_BLE_SUCCESS: registration queued.
 */
qosa_ble_error_e qosa_ble_gattc_event_register(const qosa_ble_gattc_event_reg_t *p);
/**
 * @brief Unregister GATT Client events for a handle range.
 *
 * Stops receiving notifications/indications in the previously registered range.
 *
 * @param p  Same conn + range as the matching register call; must not be NULL.
 * @return @ref QOSA_BLE_SUCCESS: unregistration queued.
 */
qosa_ble_error_e qosa_ble_gattc_event_unregister(const qosa_ble_gattc_event_reg_t *p);

/* --------------------------------------------------------------------------
 * GAP Security
 * -------------------------------------------------------------------------- */

/**
 * @brief Initiate pairing or encryption on a connection.
 *
 * For the Central role, issues a pairing request to the peer.  For the
 * Peripheral role, sends a security request to prompt the Central to pair.
 *
 * Supports two modes via @ref qosa_ble_sec_pair_mode_e:
 * - @ref QOSA_BLE_OP_MODE_SYNC  : blocks until pairing completes or timeout
 * - @ref QOSA_BLE_OP_MODE_ASYNC : fire-and-forget; result via @ref QOSA_BLE_EVT_SECURITY
 *
 * @warning Using SYNC mode from within the BLE event callback (ble_evt_cb)
 *         will cause a DEADLOCK.  The callback runs in the BTDM host task
 *         context — blocking on the SYNC semaphore prevents the task from
 *         processing the response event that would release it.  Always use
 *         ASYNC mode (the default) when calling from ble_evt_cb.
 *
 *
 * @param conn      Connection handle.
 * @param key_dist  Key distribution flags (@ref qosa_ble_key_dist_e bitmask).
 *                  Pass 0 when no IRK/CSRK distribution is needed.
 * @param mode      @ref qosa_ble_op_mode_e — ASYNC (default) or SYNC (blocking).
 * @return
 *  - @ref QOSA_BLE_SUCCESS: pairing request sent (ASYNC) or pairing completed (SYNC).
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 *  - @ref QOSA_BLE_TIMEOUT_ERR: pairing timed out (SYNC only).
 */
qosa_ble_error_e qosa_ble_gap_sec_pair(const qosa_ble_sec_pair_t *p);

/**
 * @brief Accept or reject a peer-initiated pairing request.
 *
 * Call in response to @ref QOSA_BLE_SEC_PAIR_REQ.
 *
 * Pairing result is reported via @ref QOSA_BLE_EVT_SECURITY
 * (@ref qosa_ble_sec_t), sub-event @ref QOSA_BLE_SEC_DONE.
 *
 * @param conn      Connection handle.
 * @param accept    QOSA_TRUE = accept; QOSA_FALSE = reject.
 * @param key_dist  Key distribution flags (@ref qosa_ble_key_dist_e bitmask).
 *                  Pass 0 when no IRK/CSRK distribution is needed.
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 */
qosa_ble_error_e qosa_ble_gap_sec_pair_rsp(const qosa_ble_sec_pair_rsp_t *p);

/**
 * @brief Respond with a passkey (TK) value.
 *
 * Call in response to @ref QOSA_BLE_SEC_KEY_INPUT.
 *
 * @param conn     Connection handle.
 * @param passkey  Passkey value (typically 0-999999).
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 */
qosa_ble_error_e qosa_ble_gap_sec_key_rsp(qosa_ble_conn_t conn, qosa_uint32_t passkey);

/**
 * @brief Confirm or reject a numeric comparison value.
 *
 * Call in response to @ref QOSA_BLE_SEC_NUM_CONFIRM.
 *
 * @param conn    Connection handle.
 * @param accept  QOSA_TRUE = numbers match; QOSA_FALSE = mismatch.
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 */
qosa_ble_error_e qosa_ble_gap_sec_num_rsp(qosa_ble_conn_t conn, qosa_bool_t accept);

/**
 * @brief Accept or reject a peer encryption request.
 *
 * Call in response to @ref QOSA_BLE_SEC_ENCRYPT_REQ.  On accept the platform
 * uses the bonded Long-Term Key for the peer.
 *
 * @param conn    Connection handle.
 * @param accept  QOSA_TRUE = start encryption; QOSA_FALSE = reject.
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 */
qosa_ble_error_e qosa_ble_gap_sec_encrypt_rsp(qosa_ble_conn_t conn, qosa_bool_t accept);

/**
 * @brief Accept or reject an OOB (Out-Of-Band) data exchange request.
 *
 * Call in response to @ref QOSA_BLE_SEC_OOB_REQ.
 *
 * @param conn    Connection handle.
 * @param accept  QOSA_TRUE = proceed with OOB pairing; QOSA_FALSE = reject.
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 */
qosa_ble_error_e qosa_ble_gap_sec_oob_rsp(qosa_ble_conn_t conn, qosa_bool_t accept);

/**
 * @brief Set SMP security parameters (I/O capability, MITM, LE Secure
 *        Connections, bonding).
 *
 * The resulting pairing method (Just Works / Passkey Entry / Numeric
 * Comparison) is determined by the combination of @p p->io_cap, @p p->mitm
 * and @p p->lesc.  Call after @ref qosa_ble_init() and before advertising.
 *
 * @param p  Security parameters; must not be NULL.
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p p is NULL.
 */
qosa_ble_error_e qosa_ble_gap_set_sec_param(const qosa_ble_sec_param_t *p);

/**
 * @brief Delete bonding information.
 *
 * Pass @p peer = QOSA_NULL to delete all bonds.  Pass a specific
 * address to delete only that peer's bond.
 *
 * @param peer  Peer address whose bond should be removed; QOSA_NULL = delete all.
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p peer is NULL.
 *  - @ref QOSA_BLE_NOT_SUPPORT_ERR: platform does not support bond deletion.
 */
qosa_ble_error_e qosa_ble_gap_delete_bond(const qosa_ble_addr_t *peer);


/**
 * @brief Get bond information.
 *
 * The @p query->by field selects the lookup method:
 * - @ref QOSA_BLE_BOND_BY_INDEX — query by bond-list index.
 *   @p bonded and @p encrypted are always QOSA_FALSE (device may not be connected).
 * - @ref QOSA_BLE_BOND_BY_CONN  — query by active connection handle.
 *   @p bonded and @p encrypted are populated from live link security state.
 *
 * @param query     Bond lookup descriptor; must not be NULL.
 * @param out_info  Output: filled with bond information on success.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: bond info retrieved.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: @p index out of range (BY_INDEX), or no bond.
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn or not bonded (BY_CONN).
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p query or @p out_info is NULL.
 */
qosa_ble_error_e qosa_ble_gap_get_bond_info(const qosa_ble_bond_query_t *query,
                                        qosa_ble_bond_info_t *out_info);

/**
 * @brief Cancel an ongoing pairing or authentication procedure.
 *
 * Has no effect if no pairing is in progress.
 *
 * @param conn  Connection handle.
 * @return @ref QOSA_BLE_SUCCESS: cancel request sent.
 * @note  FR_306X: BTDM does not expose a pairing-cancel API; returns NOT_SUPPORT.
 */
qosa_ble_error_e qosa_ble_gap_sec_cancel(qosa_ble_conn_t conn);
/**
 * @brief Set the maximum number of bonded devices.
 *
 * Must be called before @ref qosa_ble_init().  On FR_306X the default is 12,
 * valid range 1–16.  Can only be set once.
 *
 * @param max_size  Maximum bond entries.
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_gap_set_bond_list_size(qosa_uint8_t max_size);
/**
 * @brief Generate local OOB data for LE Secure Connections out-of-band pairing.
 *
 * The generated random and confirm values arrive via @ref QOSA_BLE_EVT_OOB_DATA
 * (@ref qosa_ble_sec_oob_data_t).  Transmit these values to the peer through
 * an out-of-band channel (NFC, QR code, serial, etc.).
 *
 * @param conn  Connection handle.
 * @return @ref QOSA_BLE_SUCCESS: generation started.
 */
qosa_ble_error_e qosa_ble_gap_sec_gen_oob_data(qosa_ble_conn_t conn);
/**
 * @brief Set a fixed passkey for the pairing process.
 *
 * When set to a non-zero value, the stack automatically uses this passkey
 * during pairing instead of requesting user input via @ref QOSA_BLE_SEC_KEY_INPUT.
 * Pass passkey=0 to revert to the event-driven model.
 *
 * @param passkey  Fixed passkey (0–999999); 0 = disable.
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_gap_sec_set_passkey(qosa_uint32_t passkey);
/**
 * @brief Set a pre-shared Long Term Key for encryption without SMP pairing.
 *
 * Enables OOB key distribution: the LTK is provisioned through a side channel
 * and registered here.  The Central should follow with @ref qosa_ble_gap_sec_pair()
 * to trigger encryption.
 *
 * @param conn          Connection handle.
 * @param ltk           16-byte LTK (little-endian).
 * @param authenticated QOSA_TRUE = LTK is authenticated (security level L4).
 * @return @ref QOSA_BLE_SUCCESS: LTK registered.
 * @note  FR_306X: not supported; returns NOT_SUPPORT.
 */
qosa_ble_error_e qosa_ble_gap_sec_set_ltk(const qosa_ble_sec_ltk_t *p);
/**
 * @brief Control whether pairing and encryption requests are auto-responded.
 *
 * Default is QOSA_TRUE: the stack automatically accepts pairing requests using
 * parameters set via @ref qosa_ble_gap_set_sec_param().  When disabled, pairing and
 * encryption requests are forwarded to the application callback as
 * @ref QOSA_BLE_EVT_SECURITY events for manual handling.
 *
 * @param auto_rsp  QOSA_TRUE = auto-respond (default); QOSA_FALSE = manual.
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_gap_sec_set_auto_rsp(qosa_bool_t auto_rsp);

/**
 * @brief Bond iteration callback — called by @ref qosa_ble_gap_foreach_bond().
 *
 * @param index     Bond list index (0-based).
 * @param info      Bond information for this entry (valid during callback only).
 * @param user_data Opaque user context pointer.
 * @return QOSA_TRUE to continue iteration; QOSA_FALSE to stop early.
 */
typedef qosa_bool_t (*qosa_ble_bond_iter_cb_t)(qosa_uint8_t index, const qosa_ble_bond_info_t *info,
                                                void *user_data);
/**
 * @brief Iterate over all bonded devices.
 *
 * Calls @p cb for each valid bond entry.  Stops early if the callback
 * returns QOSA_FALSE.  Bond entries with no stored data are skipped.
 *
 * @param cb         Iteration callback.
 * @param user_data  Opaque pointer passed to each invocation.
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_gap_foreach_bond(qosa_ble_bond_iter_cb_t cb, void *user_data);


/* --------------------------------------------------------------------------
 * RF Factory Test (non-signaling RF test per QBTFT spec)
 * -------------------------------------------------------------------------- */

/**
 * @brief Enter or exit RF test mode for non-signaling measurements.
 *
 * RF test mode suspends normal BLE protocol stack activity (scanning,
 * advertising, connections) and enables direct HCI vendor control.
 *
 * @pre  The BLE stack must be initialized via @ref qosa_ble_init().
 * @param state  1 = enter RF test mode, 0 = exit.
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_rf_test_mode_set(qosa_uint8_t state);

/**
 * @brief Query whether the device is currently in RF test mode.
 *
 * @param[out] out_state  0 = normal, 1 = in RF test mode.
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_rf_test_mode_get(qosa_uint8_t *out_state);

/**
 * @brief Enter or exit standard BLE Direct Test Mode (DTM).
 *
 * DTM routes HCI commands directly to the controller for conformance
 * testing with equipment such as CMW500/8852.  While in DTM, the UART
 * operates in HCI passthrough and AT commands are not processed.
 *
 * @param state  1 = enter DTM, 0 = exit DTM.
 * @param baud   UART baud rate (115200 or 921600).  Ignored when state=0.
 * @return
 *   - @ref QOSA_BLE_SUCCESS.
 *   - @ref QOSA_BLE_INVALID_PARAM_ERR: @p state or @p baud out of range.
 */
qosa_ble_error_e qosa_ble_rf_test_dtm(const qosa_ble_rf_test_dtm_t *p);

/**
 * @brief Start fixed-frequency TX (transmit) test.
 *
 * Sends a vendor-specific HCI command to the controller.  The TX runs
 * continuously until @ref qosa_ble_rf_test_tx_stop() is called, or until
 * the burst length expires when @p p->len > 0 (timed mode).
 *
 * @param p  TX parameters; must not be NULL.
 * @return
 *   - @ref QOSA_BLE_SUCCESS: TX started.
 *   - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p p is NULL.
 *   - @ref QOSA_BLE_INVALID_PARAM_ERR: parameter out of range.
 *   - @ref QOSA_BLE_BUSY_ERR: a TX or RX operation is already active.
 */
qosa_ble_error_e qosa_ble_rf_test_tx_start(const qosa_ble_rf_test_tx_t *p);

/**
 * @brief Stop the active TX test.
 *
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_rf_test_tx_stop(void);

/**
 * @brief Start fixed-frequency RX (receive) test with packet statistics.
 *
 * The RX runs until @ref qosa_ble_rf_test_rx_stop() is called, or until
 * @p p->timeout_ms expires.  When a timeout is configured, the result
 * is delivered via @ref QOSA_BLE_EVT_RF_TEST_RX_TIMEOUT.
 *
 * @param p  RX parameters; must not be NULL.
 * @return
 *   - @ref QOSA_BLE_SUCCESS: RX started.
 *   - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p p is NULL.
 *   - @ref QOSA_BLE_INVALID_PARAM_ERR: parameter out of range.
 *   - @ref QOSA_BLE_BUSY_ERR: a TX or RX operation is already active.
 */
qosa_ble_error_e qosa_ble_rf_test_rx_start(const qosa_ble_rf_test_rx_t *p);

/**
 * @brief Stop the active RX test and retrieve packet statistics.
 *
 * Blocks until the controller responds with the result (up to 2000 ms).
 * The underlying semaphore validates the controller response data before
 * returning — invalid/truncated controller responses return
 * @ref QOSA_BLE_EXECUTE_ERR.
 *
 * @param[out] out_result  RX statistics; may be NULL to discard.
 * @return
 *   - @ref QOSA_BLE_SUCCESS: result available in @p out_result.
 *   - @ref QOSA_BLE_TIMEOUT_ERR: controller did not respond.
 *   - @ref QOSA_BLE_EXECUTE_ERR: controller returned invalid data.
 */
qosa_ble_error_e qosa_ble_rf_test_rx_stop(qosa_ble_rf_test_rx_result_t *out_result);

/**
 * @brief Set the crystal oscillator load capacitance trim value.
 *
 * Platform-specific (FR306X only).  Affects RF frequency accuracy.
 *
 * @param value  Capacitance setting (0–255).
 * @return @ref QOSA_BLE_SUCCESS.
 */
qosa_ble_error_e qosa_ble_rf_test_oscap_set(qosa_uint8_t value);

/**
 * @brief Read the crystal oscillator load capacitance trim value.
 *
 * Blocks until the controller responds (up to 500 ms).  The underlying
 * semaphore validates the controller response data.
 *
 * @param[out] out_value  Current capacitance setting.
 * @return
 *   - @ref QOSA_BLE_SUCCESS.
 *   - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p out_value is NULL.
 *   - @ref QOSA_BLE_TIMEOUT_ERR: controller did not respond.
 *   - @ref QOSA_BLE_EXECUTE_ERR: controller returned invalid data.
 */
qosa_ble_error_e qosa_ble_rf_test_oscap_get(qosa_uint8_t *out_value);

/**
 * @brief Query the current RF test software-tracked state.
 *
 * Pure software query; no HCI interaction.
 *
 * @param[out] out_status  Current RF test status.
 * @return
 *   - @ref QOSA_BLE_SUCCESS.
 *   - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p out_status is NULL.
 */
qosa_ble_error_e qosa_ble_rf_test_status_get(qosa_ble_rf_test_status_t *out_status);

/* --------------------------------------------------------------------------
 * GAP TX Power
 * -------------------------------------------------------------------------- */

/**
 * @brief Set TX power for a connection or for advertising.
 *
 * Platform support varies.  When @p conn is @ref QOSA_BLE_INVALID_CONN,
 * the setting may apply to advertising / scanning or globally.
 *
 * @param conn     Connection handle, or QOSA_BLE_INVALID_CONN for default / global.
 * @param tx_power TX power in dBm.
 * @return
 *  - @ref QOSA_BLE_SUCCESS.
 *  - @ref QOSA_BLE_NOT_SUPPORT_ERR: platform does not support TX power control.
 */
qosa_ble_error_e qosa_ble_gap_set_tx_power(qosa_ble_conn_t conn, qosa_int8_t tx_power);

/**
 * @brief Request the peer to adjust its transmit power (LE Power Control).
 *
 * Sends an LE Power Control Request to the peer.  The peer may accept, adjust,
 * or ignore the request.  Only supported on controllers with LE Power Control.
 *
 * @param conn   Connection handle.
 * @param phy    PHY channel (1=1M, 2=2M, 3=Coded, 4=S8, 5=S2).
 * @param delta  Requested TX power adjustment in dBm.
 * @return @ref QOSA_BLE_SUCCESS: request sent.
 * @note  FR_306X: not supported; returns NOT_SUPPORT.
 */
qosa_ble_error_e qosa_ble_gap_set_remote_tx_power(qosa_ble_conn_t conn, qosa_uint8_t phy, qosa_int8_t delta);

/* --------------------------------------------------------------------------
 * GAP Link Control (RSSI / PHY)
 * -------------------------------------------------------------------------- */

/**
 * @brief Read the current RSSI of a connection.
 *
 * Supports two modes via @ref qosa_ble_read_rssi_param_t:
 * - @ref QOSA_BLE_RSSI_MODE_SYNC  : blocks until the controller responds
 *                                    or 2000 ms timeout expires.  On success,
 *                                    the RSSI value is written through @p out_rssi.
 * - @ref QOSA_BLE_RSSI_MODE_ASYNC : fire-and-forget; the result is delivered
 *                                    asynchronously via @ref QOSA_BLE_EVT_RSSI
 *                                    (@ref qosa_ble_rssi_t).  Pass @p out_rssi
 *                                    as QOSA_NULL.
 *
 * @warning  Using SYNC mode from within the BLE event callback (ble_evt_cb)
 *           will cause a DEADLOCK.  The callback runs in the BTDM host task
 *           context — blocking on the SYNC semaphore prevents the task from
 *           processing the response event that would release it.  Always use
 *           ASYNC mode (the default) when calling from ble_evt_cb.
 *
 * @param[in]  param    Connection handle and read mode.
 * @param[out] out_rssi Output RSSI value (SYNC mode only; may be QOSA_NULL
 *                       for ASYNC mode).
 * @return
 *  - @ref QOSA_BLE_SUCCESS: request accepted (SYNC: RSSI available; ASYNC: queued).
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p param->conn.
 *  - @ref QOSA_BLE_MEM_ADDR_NULL_ERR: @p out_rssi is NULL in SYNC mode.
 *  - @ref QOSA_BLE_TIMEOUT_ERR: controller did not respond in time (SYNC only).
 */
qosa_ble_error_e qosa_ble_gap_read_rssi(const qosa_ble_read_rssi_param_t *param,
                                    qosa_int8_t *out_rssi);

/**
 * @brief Request a PHY update on a connection.
 *
 * The result is delivered asynchronously via @ref QOSA_BLE_EVT_PHY_UPDATE
 * (@ref qosa_ble_phy_t) on success, or @ref QOSA_BLE_EVT_PHY_REJECT
 * (@ref qosa_ble_phy_reject_t) if the peer rejects it.
 *
 * @param conn    Connection handle.
 * @param tx_phy  Preferred TX PHY (@ref qosa_ble_phy_e); NONE is invalid.
 * @param rx_phy  Preferred RX PHY (@ref qosa_ble_phy_e); NONE is invalid.
 * @return
 *  - @ref QOSA_BLE_SUCCESS: request accepted.
 *  - @ref QOSA_BLE_NOT_CONNECTED_ERR: invalid @p conn.
 *  - @ref QOSA_BLE_INVALID_PARAM_ERR: @p tx_phy or @p rx_phy is NONE or out of range.
 *  - @ref QOSA_BLE_NOT_SUPPORT_ERR: the requested PHY is unsupported.
 */
qosa_ble_error_e qosa_ble_gap_set_phy(qosa_ble_conn_t conn, qosa_ble_phy_e tx_phy, qosa_ble_phy_e rx_phy);

/**
 * @brief Request a link-layer maximum packet size exchange with the peer.
 *
 * Larger LL payloads improve throughput for GATT transfers.
 * Result arrives via @ref QOSA_BLE_EVT_PKT_SIZE_EXCHANGE (@ref qosa_ble_pkt_size_t).
 *
 * @param p  Exchange parameters; must not be NULL.
 * @return @ref QOSA_BLE_SUCCESS: request sent.
 */
qosa_ble_error_e qosa_ble_gap_pkt_size_exchange(const qosa_ble_pkt_size_exchange_t *p);
/**
 * @brief Request the peer's link-layer supported features.
 *
 * Result arrives via @ref QOSA_BLE_EVT_LINK_FEATURE_REQ (@ref qosa_ble_link_feat_t).
 *
 * @param conn  Connection handle.
 * @return @ref QOSA_BLE_SUCCESS: request sent.
 */
qosa_ble_error_e qosa_ble_gap_get_link_features(const qosa_ble_get_link_features_t *p);
/**
 * @brief Request the peer's link-layer version information.
 *
 * Result arrives via @ref QOSA_BLE_EVT_LINK_VERSION_REQ (@ref qosa_ble_link_ver_t).
 *
 * @param conn  Connection handle.
 * @return @ref QOSA_BLE_SUCCESS: request sent.
 */
qosa_ble_error_e qosa_ble_gap_get_link_version(const qosa_ble_get_link_version_t *p);
/**
 * @brief Query the current PHY of an active connection.
 *
 * Result arrives via @ref QOSA_BLE_EVT_CONN_PHY_QUERY (@ref qosa_ble_phy_t).
 *
 * @param conn  Connection handle.
 * @return @ref QOSA_BLE_SUCCESS: request sent.
 */
qosa_ble_error_e qosa_ble_gap_get_conn_phy(const qosa_ble_get_conn_phy_t *p);
/**
 * @brief Query comprehensive link activity information.
 *
 * Returns CSA algorithm, channel map, access code, CRC init, and other
 * link-layer diagnostic data.  Result arrives via @ref QOSA_BLE_EVT_LINK_ACTIVE_INFO.
 *
 * @param conn  Connection handle.
 * @return @ref QOSA_BLE_SUCCESS: request sent.
 */
qosa_ble_error_e qosa_ble_gap_get_link_active_info(qosa_ble_conn_t conn);

/**
 * @brief 幂等注册标准 HID over GATT Service（UUID 0x1812）。
 * @note 调用上下文：BLE 初始化任务；同步执行；必须在协议栈就绪后、广播启动前调用。
 * @note 本接口仅声明 HID Service，不启用连接、不发送键鼠或媒体输入报告。
 * @return 注册或重复调用成功返回 QOSA_BLE_SUCCESS；协议栈状态非法或资源不足时返回对应错误码。
 */
qosa_ble_error_e qosa_ble_hid_gatt_add_service(void);

#ifdef __cplusplus
}
#endif

#endif /* QOSA_BLE_H */
