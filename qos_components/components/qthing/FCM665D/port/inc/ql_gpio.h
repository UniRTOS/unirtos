/**
 * @file ql_gpio.h
 * @author Jay Dong (Jay.Dong@quectel.com)
 * @brief 
 * @version 0.1
 * @date 2024-07-29
 * 
 * @copyright Copyright (c) 2024
 * 
 * @warning GPIOx 枚举,具体哪些GPIO可以使用，请参看对应模组的HD手册，引脚编号和模组上的编号一致，比如QL_GPIO0 对应模组手册上的GPIO0
 * 
 */

#ifndef __QL_GPIO_H__
#define __QL_GPIO_H__

#include "ql_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    QL_GPIO_SUCCESS                     = 0,
    QL_GPIO_EXECUTE_ERR                 = -1,
    QL_GPIO_INVALID_PARAM_ERR           = -2,
    QL_GPIO_NOT_SUPPORT                 = -3,
} ql_gpio_err_t;

/// @brief GPIOx 枚举,具体哪些GPIO可以使用，请参看对应模组的HD手册，引脚编号和模组上的编号一致，比如QL_GPIO0 对应模组手册上的GPIO0
typedef enum
{
    QL_GPIO0 = 0,
    QL_GPIO1 = 1,
    QL_GPIO2 = 2,
    QL_GPIO3 = 3,
    QL_GPIO4 = 4,
    QL_GPIO5 = 5,
    QL_GPIO6 = 6,
    QL_GPIO7 = 7,
    QL_GPIO8 = 8,
    QL_GPIO9 = 9,
    QL_GPIO10 = 10,
    QL_GPIO11 = 11,
    QL_GPIO12 = 12,
    QL_GPIO13 = 13,
    QL_GPIO14 = 14,
    QL_GPIO15 = 15,
    QL_GPIO16 = 16,
    QL_GPIO17 = 17,
    QL_GPIO18 = 18,
    QL_GPIO19 = 19,
    QL_GPIO20 = 20,
    QL_GPIO21 = 21,
    QL_GPIO22 = 22,
    QL_GPIO23 = 23,
    QL_GPIO24 = 24,
    QL_GPIO25 = 25,
    QL_GPIO26 = 26,
    QL_GPIO27 = 27,
    QL_GPIO28 = 28,
    QL_GPIO29 = 29,
    QL_GPIO30 = 30,
    QL_GPIO31 = 31,
    QL_GPIO32 = 32,
    QL_GPIO33 = 33,
    QL_GPIO34 = 34,
    QL_GPIO35 = 35,
    QL_GPIO36 = 36,
    QL_GPIO37 = 37,
    QL_GPIO38 = 38,
    QL_GPIO39 = 39,
    QL_GPIO40 = 40,
    QL_GPIO41 = 41,
    QL_GPIO42 = 42,
    QL_GPIO43 = 43,
    QL_GPIO44 = 44,
    QL_GPIO45 = 45,
    QL_GPIO46 = 46,
    QL_GPIO47 = 47,
    QL_GPIO48 = 48,
    QL_GPIO49 = 49,
    QL_GPIO50 = 50,
    QL_GPIO51 = 51,
    QL_GPIO52 = 52,
    QL_GPIO53 = 53,
    QL_GPIO54 = 54,
    QL_GPIO55 = 55,
    QL_GPIO_MAX,
} ql_gpio_num_t;

/// @brief GPIO模式枚举
typedef enum{  
    QL_GMODE_HIGH_IMPENDANCE = 0,       /**< 高阻态 */
    QL_GMODE_INPUT,                     /**< 输入，默认上拉 */
    QL_GMODE_IN_FLOATING,               /**< 输入,floating */
    QL_GMODE_IN_PD,                     /**< 输入,下拉 */    
    QL_GMODE_IN_PU,                     /**< 输入,上拉 */
    QL_GMODE_OUTPUT,                    /**< 输出 */
    QL_GMODE_OUT_OD,                    /**< 输出,开漏 */
    QL_GMODE_OUT_PP,                    /**< 输出,推挽 */
}ql_gpio_mode_t;

/// @brief GPIO电平枚举
typedef enum
{
    QL_GPIO_LEVEL_LOW = 0,      /**< 低电平 */
    QL_GPIO_LEVEL_HIGH,         /**< 高电平 */
    QL_GPIO_LEVEL_ERROR,        /**< 错误 */
} ql_gpio_level_t;

/// @brief GPIO中断触发方式枚举
typedef enum
{
    Ql_GPIO_ARG_INTR_MODE_LOW       = 0,    /**< 低电平触发 */
    Ql_GPIO_ARG_INTR_MODE_HIGH      = 1,    /**< 高电平触发 */
    Ql_GPIO_ARG_INTR_MODE_P_EDGE    = 2,    /**< 上升沿触发 */
    Ql_GPIO_ARG_INTR_MODE_N_EDGE    = 3,    /**< 下降沿触发 */
} ql_gpio_irq_trigger_t;

/// @brief GPIO中断回调函数
typedef void (*ql_gpio_irq_cb_t)(ql_gpio_level_t level);

/**
 * @brief 初始化指定的GPIO引脚
 * 
 * @param gpio_num GPIO引脚编号
 * @param mode GPIO模式
 * @param level GPIO初始电平
 * @return ql_ret_t 返回GPIO操作的错误码
 * 
 * @note GPIO初始电平仅针对输出有效
 */
ql_ret_t ql_gpio_init(ql_gpio_num_t gpio_num, ql_gpio_mode_t mode, ql_gpio_level_t level);

/**
 * @brief 去初始化指定的GPIO引脚
 * 
 * @param gpio_num GPIO引脚编号
 * @return ql_ret_t 返回GPIO操作的错误码
 */
ql_ret_t ql_gpio_deinit(ql_gpio_num_t gpio_num);

/**
 * @brief 设置指定GPIO引脚的电平
 * 
 * @param gpio_num GPIO引脚编号
 * @param output_level 要设置的电平
 * @return ql_ret_t 返回GPIO操作的错误码
 */
ql_ret_t ql_gpio_set_level(ql_gpio_num_t gpio_num, ql_gpio_level_t output_level);

/**
 * @brief 反转指定GPIO引脚的电平
 * 
 * @param gpio_num GPIO引脚编号
 * @return ql_ret_t 返回GPIO操作的错误码
 */
ql_ret_t ql_gpio_set_level_reverse(ql_gpio_num_t gpio_num);

/**
 * @brief 获取指定GPIO引脚的电平
 * 
 * @param gpio_num GPIO引脚编号
 * @param input_level 指向存储读取电平值的变量的指针
 * @return ql_ret_t 返回GPIO操作的错误码
 * 
 * @note 只有在GPIO引脚配置为输入模式时，才能获取其电平状态
 */
ql_ret_t ql_gpio_get_level(ql_gpio_num_t gpio_num, uint32_t *input_level);

/**
 * @brief 初始化指定GPIO引脚的中断配置
 * 
 * @param gpio_num GPIO引脚编号
 * @param trigger 中断触发类型
 * @param callback 中断回调函数
 * @return ql_ret_t 返回GPIO操作的错误码
 */
ql_ret_t ql_gpio_int_init(ql_gpio_num_t gpio_num, ql_gpio_irq_trigger_t trigger, ql_gpio_irq_cb_t callback);

/**
 * @brief 禁用指定GPIO引脚的中断
 * 
 * @param gpio_num GPIO引脚编号
 * @return ql_ret_t 返回GPIO操作的错误码
 * 
 * @note 建议使用 ql_gpio_int_enable，弃用该接口
 */
ql_ret_t ql_gpio_int_disable(ql_gpio_num_t gpio_num);

/**
 * @brief 控制指定GPIO引脚的中断使能状态
 * 
 * @param gpio_num GPIO引脚编号
 * @param enable qTRUE表示开启中断，qFALSE表示关闭中断
 * @return ql_ret_t 返回GPIO操作的错误码
 * 
 * @note 需要先使用 ql_gpio_int_init 配置好中断，才能使用该接口进行开启
 */
ql_ret_t ql_gpio_int_enable(ql_gpio_num_t gpio_num, qBOOL enable);


#ifdef __cplusplus
} /*"C" */
#endif
#endif /* QL_GPIO_H */
