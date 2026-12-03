/*****************************************************************/ /**
* @file qosa_gpio_internel.h
* @brief
* @author harry.li@quectel.com
* @date 2025-08-26
*
* @copyright Copyright (c) 2023 Quectel Wireless Solution, Co., Ltd.
* All Rights Reserved. Quectel Wireless Solution Proprietary and Confidential.
*
* @par EDIT HISTORY FOR MODULE
* <table>
* <tr><th>Date <th>Version <th>Author <th>Description
* <tr><td>2025-08-26 <td>1.0 <td>harry.Li <td> Init
* </table>
**********************************************************************/

#ifndef __QOSA_GPIO_INTERNEL_H__
#define __QOSA_GPIO_INTERNEL_H__
#include "qosa_gpio.h"

#define QOSA_GPIO_GROUP_MAX     (16)
#define QOSA_GPIO_GROUP_PORT(x) (x >> 4)
#define QOSA_GPIO_GROUP_NUM(x)  (x & 0x0F)
#define QOSA_PIN_NONE           0xFF

typedef void (*qosa_isr_callback)(void *arvg);

typedef struct
{
    qosa_bool_t          is_init;
    qosa_bool_t          IntcEnabled;
    qosa_gpio_direction_e  gpio_dir;
    qosa_gpio_pull_e     gpio_mode;
    qosa_gpio_debounce_e mode;
    qosa_gpio_trigger_e  isr_mode;
    qosa_isr_callback    ISR;
    qosa_gpio_num_e      gpio_num;
    void                *user_ctx;
} qosa_gpio_handle_t;

/**
 * @brief STD需要初始化的GPIO枚举
 */
typedef enum
{
    QOSA_GPIO_DCD,
    QOSA_GPIO_NET_MODE,
    QOSA_GPIO_STATUS,
    QOSA_GPIO_NET_STATUS,
    QOSA_GPIO_RI,
    QOSA_GPIO_AP_READY,
    QOSA_GPIO_SLEEP_IND,
    QOSA_GPIO_VDD_EXT,
    /* Begin: Camera gpio Pin */
    QOSA_GPIO_CAMERA_PWDN,
    QOSA_GPIO_CAMERA_POWER,
    /* End: Camera gpio Pin */
    /* Begin: GNSS gpio Pin */
    QOSA_GPIO_GNSS_RESET,
    QOSA_GPIO_GNSS_WAKEUPAP,
    QOSA_GPIO_GNSS_LDO_EN,
    QOSA_GPIO_GNSS_VMAIN_EN,
    /* End: GNSS gpio Pin */
    QOSA_GPIO_STD_MAX = 0x50,
    /* Begin: Camera Pin */
    QOSA_FUNC_CAMERA_I2C_SCL,
    QOSA_FUNC_CAMERA_I2C_SDA,
    QOSA_FUNC_CAMERA_MCLK,
    QOSA_FUNC_CAMERA_SPI_CLK,
    QOSA_FUNC_CAMERA_DATA0,
    QOSA_FUNC_CAMERA_DATA1,
    /* End: Camera Pin */
    /* Begin: GNSS  Pin */
    QOSA_FUNC_GNSS_TX,
    QOSA_FUNC_GNSS_RX,
    /* End: GNSS  Pin */
    QOSA_FUNC_STD_MAX,
} qosa_std_num_e;

typedef struct
{
    qosa_pin_cfg_t pin_cfg; /*!< 开放给客户的GPIO配置结构体 */
    qosa_uint32_t  paddr;   /*!< 要操作的PIN NUM对应的paddr地址 */
    qosa_std_num_e std_num; /*!< std需要初始化的pin */
} qosa_internel_pin_cfg_t;

/**
 * @brief 获取标准使用的部分GPIO NUM
 *
 * 根据标准枚举类型，从映射表中查找对应的GPIO NUM
 *
 * @param std_num_type 用于索引GPIO映射表
 * @param gpio_num 指向GPIO编号的指针，用于返回查找到的GPIO编号
 *
 * @return 无返回值
 */
void qosa_get_std_gpio_num(qosa_std_num_e std_num_type, qosa_gpio_num_e *gpio_num);

/**
 * @brief 获取标准引脚号
 *
 * 根据标准枚举类型，从预定义的映射表中查找对应的物理引脚号。
 * 该函数主要用于将标准化的引脚编号转换为实际的物理引脚编号。
 *
 * @param[in] std_num_type
 *          - 标准引脚枚举类型，用于索引GPIO映射表
 * @param[out] pin_num
 *          - 指向引脚号的指针，用于返回查找到的物理引脚号
 *
 * @return void
 *         - 无返回值，结果通过pin_num参数返回
 *
 * @note 如果在映射表中找不到对应的标准引脚类型，pin_num将被设置为0xFF
 */
void qosa_get_std_pin_num(qosa_std_num_e std_num_type, qosa_uint8_t *pin_num);


/**
 * @brief 检查指定 GPIO 是否已被初始化
 *
 * @param[in] qosa_gpio_num_e gpio_num
 *           - 配置要操作的GPIO NUM号
 *
 * @return qosa_bool_t
 *         - 如果 GPIO 已被初始化则返回QOSA_TRUE；
 *         - GPIO 未被初始化则返回QOSA_FALSE。
 */
qosa_bool_t qosa_gpio_check_is_used(qosa_gpio_num_e gpio_num);

/**
 * @brief 配置 GPIO 在系统从睡眠模式唤醒后的恢复行为
 *
 * 当系统从低功耗睡眠模式退出时，部分 GPIO 状态可能丢失或需要重新配置。
 * 本函数用于为指定 GPIO 设置唤醒后的恢复配置,以确保其在唤醒后能按预期工作。
 *
 * @param[in] qosa_gpio_num_e gpio_num
 *           - 配置要操作的GPIO NUM号
 *
 * @return qosa_int8_t
 *         - 返回GPIO引脚方向 0:输入 1:输出
 *         - 参考枚举qosa_gpio_direction_e
 */
qosa_int8_t qosa_gpio_sleep_exit_config(qosa_gpio_num_e gpio_num);

#endif /* __QOSA_GPIO_INTERNEL_H__ */
