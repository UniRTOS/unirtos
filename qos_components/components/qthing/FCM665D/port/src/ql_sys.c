#include "ql_sys.h"
#include "ql_type.h"
#include "ql_assert.h"
#include "ql_os.h"
#include <components/system.h>
#include "reset_reason.h"
#include <driver/flash_partition.h>
// #include "vendor_flash_partition.h"

#ifdef BK_PARTITION_FACTORY_A_USER
#define QL_FACTORY_DATA_PARTITION		        BK_PARTITION_FACTORY_A_USER
#endif
#ifdef BK_PARTITION_FACTORY_B_USER
#define QL_FACTORY_DATA_PARTITION_BACKUP		BK_PARTITION_FACTORY_B_USER
#endif
#define QL_SN_START_OFFSET				        (0)

/**
 * @brief 立即重启模组
 *
 * @return ql_ret_t
 */
ql_ret_t ql_sys_reboot(void) {
    bk_reboot();
    return QL_SYS_EXECUTE_ERR;
}

/**
 * @brief 扩展接口，支持模组延时重启
 *
 * @param delay_ms
 * @return ql_ret_t
 */
ql_ret_t ql_sys_reboot_delay(uint32_t delay_ms) {
    ql_os_task_sleep_ms(delay_ms);
    bk_reboot();
    return QL_SYS_EXECUTE_ERR;
}

/**
 * @brief 获取模组重启的原因
 *
 * @return ql_sys_reboot_source_status_e
 */
ql_sys_reboot_source_status_e ql_sys_get_reboot_reason(void) {
    switch (reset_reason_init()) {
        case RESET_SOURCE_POWERON:
            return QL_SYS_REBOOT_SOURCE_POWERON;

        case RESET_SOURCE_REBOOT:
            return QL_SYS_REBOOT_SOURCE_REBOOT;

        case RESET_SOURCE_WATCHDOG:
            return QL_SYS_REBOOT_SOURCE_WATCHDOG;

        case RESET_SOURCE_DEEPPS_GPIO:
            return QL_SYS_REBOOT_SOURCE_DEEPPS_GPIO;

        case RESET_SOURCE_DEEPPS_RTC:
            return QL_SYS_REBOOT_SOURCE_DEEPPS_RTC;

        case RESET_SOURCE_DEEPPS_TOUCH:
            return QL_SYS_REBOOT_SOURCE_DEEPPS_TOUCH;

        case RESET_SOURCE_CRASH_ILLEGAL_JUMP:
            return QL_SYS_REBOOT_SOURCE_CRASH_ILLEGAL_JUMP;

        case RESET_SOURCE_CRASH_UNDEFINED:
            return QL_SYS_REBOOT_SOURCE_CRASH_UNDEFINED;

        case RESET_SOURCE_CRASH_PREFETCH_ABORT:
            return QL_SYS_REBOOT_SOURCE_CRASH_PREFETCH_ABORT;

        case RESET_SOURCE_CRASH_DATA_ABORT:
            return QL_SYS_REBOOT_SOURCE_CRASH_DATA_ABORT;

        case RESET_SOURCE_CRASH_UNUSED:
            return QL_SYS_REBOOT_SOURCE_CRASH_UNUSED;

        case RESET_SOURCE_CRASH_ILLEGAL_INSTRUCTION:
            return QL_SYS_REBOOT_SOURCE_CRASH_ILLEGAL_INSTRUCTION;

        case RESET_SOURCE_CRASH_MISALIGNED:
            return QL_SYS_REBOOT_SOURCE_CRASH_MISALIGNED;

        case RESET_SOURCE_CRASH_ASSERT:
            return QL_SYS_REBOOT_SOURCE_CRASH_ASSERT;

        case RESET_SOURCE_DEEPPS_USB:
            return QL_SYS_REBOOT_SOURCE_DEEPPS_USB;

        case RESET_SOURCE_SUPER_DEEP:
            return QL_SYS_REBOOT_SOURCE_SUPER_DEEP;

        case RESET_SOURCE_NMI_WDT:
            return QL_SYS_REBOOT_SOURCE_NMI_WDT;

        case RESET_SOURCE_HARD_FAULT:
            return QL_SYS_REBOOT_SOURCE_HARD_FAULT;

        case RESET_SOURCE_MPU_FAULT:
            return QL_SYS_REBOOT_SOURCE_MPU_FAULT;

        case RESET_SOURCE_BUS_FAULT:
            return QL_SYS_REBOOT_SOURCE_BUS_FAULT;

        case RESET_SOURCE_USAGE_FAULT:
            return QL_SYS_REBOOT_SOURCE_USAGE_FAULT;

        case RESET_SOURCE_SECURE_FAULT:
            return QL_SYS_REBOOT_SOURCE_SECURE_FAULT;

        case RESET_SOURCE_DEFAULT_EXCEPTION:
            return QL_SYS_REBOOT_SOURCE_DEFAULT_EXCEPTION;

        case RESET_SOURCE_OTA_REBOOT:
            return QL_SYS_REBOOT_SOURCE_OTA_REBOOT;

        case RESET_SOURCE_UNKNOWN:
        default:
            // Chip power on the value of start address may not always be 0
            // return "unknown";
            return QL_SYS_REBOOT_SOURCE_UNKNOWN;
    }
}

/**
 * @brief 获取模组序列号
 *
 * @param sn 存放返回SN号字符串的数组指针，且该数组的长度必须大于等于32个字节，建议32字节
 * @return ql_ret_t
 */
ql_ret_t ql_sys_module_sn_read(uchar* sn) {
    QL_RETURN_IF_NULL(sn, QL_SYS_INVALID_PARAM_ERR);
    memset(sn, 0x0, QL_SN_STR_LEN);
#if defined(CONFIG_FLASH) && defined(QL_FACTORY_DATA_PARTITION)
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_flash_partition_read(QL_FACTORY_DATA_PARTITION, sn, QL_SN_START_OFFSET, QL_SN_STR_LEN),
        BK_OK, QL_SYS_EXECUTE_ERR
    );
#else
    return QL_SYS_NOT_SUPPORT;
#endif
    return QL_SYS_SUCCESS;
}
