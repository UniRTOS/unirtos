/**
 * @file ql_gpio.c
 * @author Jay Dong (Jay.Dong@quectel.com)
 * @brief 
 * @version 0.1
 * @date 2024-07-29
 * 
 * @copyright Copyright (c) 2024
 * 
 */
#include "ql_gpio.h"
#include "ql_defines.h"

static gpio_id_t ql_gpio_num2gpio_id(ql_gpio_num_t gpio_num)
{
    //TODO: covert the ql_gpio_num_t to gpio_id_t for bk7258
    return (gpio_id_t)gpio_num;
}

/**
 * @brief 
 * 
 * @return ql_ret_t 
 */
ql_ret_t ql_gpio_deinit(ql_gpio_num_t gpio_num)
{
    return bk_gpio_driver_deinit();
}

/**
 * @brief 
 * 
 * @param gpio_num 
 * @param mode 
 * @param levle 
 * @return ql_ret_t 
 */
ql_ret_t ql_gpio_init(ql_gpio_num_t gpio_num, ql_gpio_mode_t mode, ql_gpio_level_t level)
{
    gpio_config_t gpio_cfg;
    if((gpio_num<0||gpio_num>QL_GPIO_MAX)||(mode<0||mode>7)||(level<0||level>1)){
        return QL_GPIO_INVALID_PARAM_ERR;
    }
    gpio_id_t gpio_id = ql_gpio_num2gpio_id(gpio_num);

    //output mode
    if(QL_GMODE_OUT_OD == mode || QL_GMODE_OUT_PP == mode || QL_GMODE_OUTPUT == mode)
    {
        gpio_cfg.io_mode = GPIO_OUTPUT_ENABLE;
        gpio_dev_unmap(gpio_id); 
        gpio_cfg.func_mode = GPIO_SECOND_FUNC_DISABLE; //disable the gpio second function.
        bk_gpio_set_config(gpio_id, &gpio_cfg);
        bk_gpio_enable_output(gpio_id);
        if(QL_GPIO_LEVEL_HIGH == level){
            bk_gpio_set_output_high(gpio_id);
        }else{
            bk_gpio_set_output_low(gpio_id);
        }
    //input mode
    }else if(QL_GMODE_IN_FLOATING == mode || QL_GMODE_IN_PD == mode || QL_GMODE_IN_PU == mode 
            || QL_GMODE_INPUT == mode || QL_GMODE_HIGH_IMPENDANCE == mode){
            gpio_cfg.io_mode = GPIO_INPUT_ENABLE;
        if(QL_GMODE_IN_FLOATING == mode){
            gpio_cfg.pull_mode = GPIO_PULL_DISABLE;
        }else if(QL_GMODE_IN_PD == mode){
            gpio_cfg.pull_mode = GPIO_PULL_DOWN_EN;
        }else{
            gpio_cfg.pull_mode = GPIO_PULL_UP_EN;
        }
        gpio_dev_unmap(gpio_id); 
        gpio_cfg.func_mode = GPIO_SECOND_FUNC_DISABLE; //disable the gpio second function.
        bk_gpio_set_config(gpio_id, &gpio_cfg);
        bk_gpio_enable_input(gpio_id);
    }else{
        gpio_cfg.io_mode = GPIO_IO_DISABLE;
    }

    return QL_GPIO_SUCCESS;
}

/**
 * @brief 
 * 
 * @param gpio_num 
 * @param irq_trigger 
 * @param cb 
 * @return ql_ret_t 
 */
ql_ret_t ql_gpio_int_init(ql_gpio_num_t gpio_num, ql_gpio_irq_trigger_t irq_trigger, ql_gpio_irq_cb_t cb)
{
    if((gpio_num<0||gpio_num>QL_GPIO_MAX)||(irq_trigger<0||irq_trigger>3)){
        return QL_GPIO_INVALID_PARAM_ERR;
    }
    ql_ret_t ret = 0;
    gpio_id_t gpio_id = ql_gpio_num2gpio_id(gpio_num);
    ret =  bk_gpio_set_interrupt_type(gpio_id, irq_trigger);
    ret =  bk_gpio_register_isr(gpio_id, (gpio_isr_t)cb);
    // ret =  bk_gpio_enable_interrupt(gpio_id);
    return ret;
}

/**
 * @brief 
 * 
 * @param gpio_num 
 * @param enable 
 * @return ql_ret_t 
 */
ql_ret_t ql_gpio_int_enable(ql_gpio_num_t gpio_num, bool enable)
{
    if(gpio_num<0||gpio_num>QL_GPIO_MAX){
        return QL_GPIO_INVALID_PARAM_ERR;
    }
    gpio_id_t gpio_id = ql_gpio_num2gpio_id(gpio_num);
    if(enable){
        bk_gpio_enable_interrupt(gpio_id);
        return QL_GPIO_SUCCESS;
    }
    bk_gpio_disable_interrupt(gpio_id);
    return QL_GPIO_SUCCESS;
}

/**
 * @brief 
 * 
 * @param gpio_num 
 * @return ql_gpio_level_t 
 */
ql_ret_t ql_gpio_get_level(ql_gpio_num_t gpio_num, uint32_t *input_level)
{
    if(gpio_num<0||gpio_num>QL_GPIO_MAX){
        return QL_GPIO_INVALID_PARAM_ERR;
    }
    gpio_id_t gpio_id = ql_gpio_num2gpio_id(gpio_num);
    if(bk_gpio_get_input(gpio_id)){
        *input_level= QL_GPIO_LEVEL_HIGH;
        return QL_GPIO_SUCCESS;
    }else{
        *input_level= QL_GPIO_LEVEL_LOW;
        return QL_GPIO_SUCCESS;
    }
}

/**
 * @brief 
 * 
 * @param gpio_num 
 * @return ql_ret_t 
 */
ql_ret_t ql_gpio_set_level_reverse(ql_gpio_num_t gpio_num)
{
    if(gpio_num<0||gpio_num>QL_GPIO_MAX){
        return QL_GPIO_INVALID_PARAM_ERR;
    }
    gpio_id_t gpio_id = ql_gpio_num2gpio_id(gpio_num);
    extern bool bk_gpio_get_output(gpio_id_t gpio_id);
    if(bk_gpio_get_output(gpio_id)){
        bk_gpio_set_output_low(gpio_id);
        return  QL_GPIO_SUCCESS;
    }
    else {
        bk_gpio_set_output_high(gpio_id);
        return QL_GPIO_SUCCESS; 
    }
}

/**
 * @brief 
 * 
 * @param gpio_num 
 * @param level 
 * @return ql_ret_t 
 */
ql_ret_t ql_gpio_set_level(ql_gpio_num_t gpio_num, ql_gpio_level_t level)
{
    if((gpio_num<0||gpio_num>QL_GPIO_MAX)||(level<0||level>1)){
        return QL_GPIO_INVALID_PARAM_ERR;
    }
    gpio_id_t gpio_id = ql_gpio_num2gpio_id(gpio_num);
    if(QL_GPIO_LEVEL_HIGH == level){
        bk_gpio_set_output_high(gpio_id);
        return  QL_GPIO_SUCCESS;
    }else{
        bk_gpio_set_output_low(gpio_id);
        return QL_GPIO_SUCCESS;
    }
}
