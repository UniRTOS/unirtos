/*****************************************************************/ /**
* @file qosa_lpm.c
* @brief
* @author harry.li@quectel.com
* @date 2025-05-8
*
* @copyright Copyright (c) 2023 Quectel Wireless Solution, Co., Ltd.
* All Rights Reserved. Quectel Wireless Solution Proprietary and Confidential.
*
* @par EDIT HISTORY FOR MODULE
* <table>
* <tr><th>Date <th>Version <th>Author <th>Description
* <tr><td>2025-05-8 <td>1.0 <td>harry.Li <td> Init
* </table>
**********************************************************************/

#ifndef __QOSA_LPM_INTERNEL_H__
#define __QOSA_LPM_INTERNEL_H__

#include "qosa_def.h"
#include "qosa_sys.h"
#include "qosa_lpm.h"
#include "system_public_lpm.h"

#include "sockets.h"

#include "slpman.h"


//*******************************************************************************************************************************
//**************************************************无需适配的结构体,移芯平台侧的结构体*********************************************
//*******************************************************************************************************************************
/**
 * @enum qosa_lpm_wakeup_parameter
 * @brief 保存用户配置的wakeup pin的上下文
 */
typedef struct
{
    APmuWakeupPad_e wakeup_num;
    qosa_wakeup_pin_interrupt_cb pfunc;
    void *arvg;
}qosa_lpm_wakeup_parameter;


typedef struct
{
    qosa_uint8_t pin_num;
    APmuWakeupPad_e wakeup_num;
}qosa_internel_wakeup_pin_cfg_t;

//*******************************************************************************************************************************
//**************************************************无需适配的 API,移芯平台侧的API***************************************************
//*******************************************************************************************************************************

/**
 * @brief 更新唤醒引脚的tick计数
 * @details 当唤醒引脚触发中断时，调用此函数更新系统tick计数，用于低功耗管理
 * 
 * @param wakeup_pin_num 唤醒引脚编号，指定需要更新的唤醒引脚
 */
void qosa_lpm_plat_pin_update_tick(APmuWakeupPad_e wakeup_pin_num);

/**
 * @brief 获取唤醒配置参数
 * @details 返回系统中保存的唤醒引脚配置参数，包含唤醒引脚编号、中断回调函数等信息
 * 
 * @return qosa_lpm_wakeup_parameter* 唤醒配置参数指针，指向保存唤醒配置的结构体
 */
qosa_lpm_wakeup_parameter* qosa_wakeup_cfg(void);

void qosa_lpm_plat_uart_update_tick(void);


//*******************************************************************************************************************************
//**************************************************每个平台需要适配的 API，lpm.c需要的API*****************************************
//*******************************************************************************************************************************

/**
 * @brief PSM初始化,比qosa_lpm_plat_init先执行
 * @details 初始化平台的PSM功能，配置相关的硬件寄存器和中断，为进入低功耗模式做准备
 * 
 */
void qosa_lpm_plat_psm_init(void);

/**
 * @brief 平台LPM初始化
 * @details 初始化平台的低功耗管理模块，包括配置唤醒源、设置睡眠模式等
 * 
 */
void qosa_lpm_plat_init(void);

/**
 * @brief RRC快速释放触发
 * @details 快速释放射频前端控制（RFC）的触发信号
 * 
 * 上下文：qosa_lpm_rfr_check_task_process(task)
 */
void qosa_lpm_plat_rfc_trigger_release(void);

/**
 * @brief 检查RFR是否有数据
 * @details 检查射频接收（RFR）是否有待处理的数据，用于判断系统是否需要RRC快速释放
 * 
 * @return qosa_bool_t 返回TRUE表示RFR没有数据，可以进入低功耗；返回FALSE表示有数据待处理
 * 
 * 上下文：qosa_lpm_rfr_check_task_process(task)
 */
qosa_bool_t qosa_lpm_plat_rfr_no_data(void);

/**
 * @brief 获取DTR电平状态
 * @details 获取数据终端就绪（DTR）信号的电平状态，用于判断外部设备是否允许系统进入低功耗模式
 * 
 * @return qosa_bool_t 返回QOSA_TRUE表示DTR为高电平，允许进入低功耗；返回QOSA_FALSE表示DTR为低电平
 * 
 * 上下文：qosa_lpm_dtr_check(task/中断)(平台侧决定)
 */
qosa_bool_t qosa_lpm_plat_get_dtr_level(void);

/**
 * @brief 更新LPM投票状态
 * @details 根据指定的LPM状态更新投票标志，用于控制系统进入或退出低功耗模式
 *          此函数在lpm.c被qosa_lpm_task_process(task)调用，用于投票给原厂闭源代码，控制着整个系统能否进休眠
 * 
 * @param state LPM状态，指定要更新的状态类型
 * @param lpm_flag LPM标志指针
 * 
 * 上下文：qosa_lpm_task_process(task)
 */
void qosa_lpm_system_vote_update(qosa_lpm_state_e state, qosa_lpm_flag_t *lpm_flag);

/**
 * @brief lpm模式变更函数，每次发送qsclk指令会执行该函数
 * @param lpm_flag LPM标志指针
 * 
 * 上下文：qosa_lpm_task_process(task)
 */
void qosa_lpm_plat_mode_update_evt(qosa_lpm_flag_t *lpm_flag);

/**
 * @brief 准备进入睡眠模式回调
 * @details 在系统进入睡眠模式前进行准备工作
 * 
 * @param msg LPM消息，包含lpm task事件类型
 * 
 * 上下文：qosa_lpm_task_process(task)
 */
void qosa_lmp_plat_prepare_sleep(qosa_lpm_msg_t msg);

/**
 * @brief 恢复唤醒后的回调
 * @details 系统从低功耗模式唤醒后
 * 
 * @param msg LPM消息，包含lpm task事件类型
 * 
 * 上下文：qosa_lpm_task_process(task)
 */
void qosa_lpm_plat_restore_wakeup(qosa_lpm_msg_t msg);

/**
 * @brief 打印睡眠调试信息,平台侧实现，该函数调用之前会先打印投票情况
 * @details 输出睡眠相关的调试信息，用于调试和问题排查
 * 
 * 上下文：qosa_lpm_log_task_process(task)
 */
void qosa_lpm_plat_sleep_debug_print(void);




#endif /* __QOSA_LPM_INTERNEL_H__ */