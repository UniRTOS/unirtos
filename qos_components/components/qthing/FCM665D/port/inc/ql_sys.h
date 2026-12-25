/**
 * @file ql_sys.h
 * @author ZhangYuanyuan (yuan.zhang@quectel.com)
 * @brief 
 * @version 0.1
 * @date 2024-04-25
 * 
 * Copyright (c) 2024, Quectel Wireless Solutions Co., Ltd. All rights reserved. Quectel Wireless Solutions Proprietary and Confidential.
 * 
 */
#ifndef QL_SYS_H
#define QL_SYS_H

#include "ql_type.h"

#ifdef __cplusplus
extern "C" {
#endif

#define QL_SN_STR_LEN					            (32)

typedef enum {
    QL_SYS_SUCCESS                                  = 0,
    QL_SYS_EXECUTE_ERR                              = -1,
    QL_SYS_INVALID_PARAM_ERR                        = -2,
    QL_SYS_NOT_SUPPORT                              = -3,
} ql_sys_errcode_e;

typedef enum 
{
    QL_SYS_REBOOT_SOURCE_POWERON                    = 0x00,
    QL_SYS_REBOOT_SOURCE_REBOOT                     = 0x01,
    QL_SYS_REBOOT_SOURCE_WATCHDOG                   = 0x02,
    QL_SYS_REBOOT_SOURCE_DEEPPS_GPIO,
    QL_SYS_REBOOT_SOURCE_DEEPPS_RTC,
    QL_SYS_REBOOT_SOURCE_DEEPPS_TOUCH,
    QL_SYS_REBOOT_SOURCE_CRASH_ILLEGAL_JUMP,
    QL_SYS_REBOOT_SOURCE_CRASH_UNDEFINED,
    QL_SYS_REBOOT_SOURCE_CRASH_PREFETCH_ABORT,
    QL_SYS_REBOOT_SOURCE_CRASH_DATA_ABORT,
    QL_SYS_REBOOT_SOURCE_CRASH_UNUSED,
    QL_SYS_REBOOT_SOURCE_CRASH_ILLEGAL_INSTRUCTION,
    QL_SYS_REBOOT_SOURCE_CRASH_MISALIGNED,
    QL_SYS_REBOOT_SOURCE_CRASH_ASSERT,
    QL_SYS_REBOOT_SOURCE_DEEPPS_USB,
    QL_SYS_REBOOT_SOURCE_SUPER_DEEP,
    QL_SYS_REBOOT_SOURCE_NMI_WDT,
    QL_SYS_REBOOT_SOURCE_HARD_FAULT,
    QL_SYS_REBOOT_SOURCE_MPU_FAULT,
    QL_SYS_REBOOT_SOURCE_BUS_FAULT,
    QL_SYS_REBOOT_SOURCE_USAGE_FAULT,
    QL_SYS_REBOOT_SOURCE_SECURE_FAULT,
    QL_SYS_REBOOT_SOURCE_DEFAULT_EXCEPTION,
    QL_SYS_REBOOT_SOURCE_OTA_REBOOT,
    QL_SYS_REBOOT_SOURCE_UNKNOWN                    = 0xFF
}ql_sys_reboot_source_status_e;

/**
 * @brief 立即重启模组
 * 
 * @return ql_ret_t 
 */
ql_ret_t ql_sys_reboot(void);

/**
 * @brief 扩展接口，支持模组延时重启
 * 
 * @param delay_ms 
 * @return ql_ret_t 
 */
ql_ret_t ql_sys_reboot_delay(uint32_t delay_ms);

/**
 * @brief 获取模组重启的原因
 * 
 * @return ql_sys_reboot_source_status_e 
 */
ql_sys_reboot_source_status_e ql_sys_get_reboot_reason(void);

/**
 * @brief 获取模组序列号
 * 
 * @param sn 存放返回SN号字符串的数组指针，且该数组的长度必须大于等于32个字节，建议32字节
 * @return ql_ret_t 
 */
ql_ret_t ql_sys_module_sn_read(uchar* sn);

#ifdef __cplusplus
}
#endif

#endif // __QL_SYS_H__
