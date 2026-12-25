#include "qhal_gpio.h"
#include "qhal_errorCode.h"
#include "ql_gpio.h"
#include "qhal_log.h"
oprt_ret Qhal_gpio_init(Qhal_gpioType_t type, Qhal_gpioNum_t gpioNum, const Qhal_gpioCfg_t *cfg)
{
    ql_gpio_err_t ret = 0;
    ql_gpio_mode_t  gpio_mode = 0;
    if ((QHAL_GPIO_TYPE_A != type) || (gpioNum >= QHAL_GPIO_NUM_MAX) || (NULL == cfg))
    {
        Qhal_log_output("[GPIO] %s invalid param\n",__func__);
        return OPRT_INVALID_PARM; 
    }
    switch (cfg->mode)
    {
    case QHAL_GPIO_PULLUP:
        gpio_mode = QL_GMODE_IN_PU;
        break;
    case QHAL_GPIO_PULLDOWN:
        gpio_mode = QL_GMODE_IN_PD;
        break;
    case QHAL_GPIO_HIGH_IMPEDANCE:
        gpio_mode = QL_GMODE_HIGH_IMPENDANCE;
        break;
    case QHAL_GPIO_FLOATING:
        gpio_mode =  QL_GMODE_IN_FLOATING;
        break;
    case QHAL_GPIO_PUSH_PULL:
        gpio_mode = QL_GMODE_OUT_PP;
        break;
    case QHAL_GPIO_OPENDRAIN:
        gpio_mode = QL_GMODE_OUT_OD;
        break;
    case QHAL_GPIO_OPENDRAIN_PULLUP:
        gpio_mode = QL_GMODE_OUTPUT;
        break;
    default:
        break;
    }
    ret = ql_gpio_init(gpioNum, gpio_mode,cfg->level);
    if(QL_GPIO_SUCCESS != ret)
    {
        return OPRT_COM_ERROR;
    }
    if(QL_GMODE_OUTPUT == gpio_mode)
    {    
        ret = ql_gpio_set_level(gpioNum, cfg->level);
        if(QL_GPIO_SUCCESS != ret)
        {
            return OPRT_COM_ERROR;
        }
    }
    return OPRT_OK;
}

oprt_ret Qhal_gpio_deinit(Qhal_gpioType_t type, Qhal_gpioNum_t gpioNum)
{
    if ((QHAL_GPIO_TYPE_A != type) || (gpioNum >= QHAL_GPIO_NUM_MAX))
    {
        Qhal_log_output("[GPIO] %s invalid param\n",__func__);
        return OPRT_INVALID_PARM; 
    }
    if(QL_GPIO_SUCCESS != ql_gpio_int_disable(gpioNum))
    {
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}

oprt_ret Qhal_gpio_write(Qhal_gpioType_t type, Qhal_gpioNum_t gpioNum, Qhal_gpioLevel_e level)
{
    if ((QHAL_GPIO_TYPE_A != type) || (gpioNum >= QHAL_GPIO_NUM_MAX))
    {
        Qhal_log_output("[GPIO] %s invalid param\n",__func__);
        return OPRT_INVALID_PARM; 
    }
    if(QL_GPIO_SUCCESS != ql_gpio_set_level(gpioNum, level))
    {
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
}

oprt_ret Qhal_gpio_read(Qhal_gpioType_t type, Qhal_gpioNum_t gpioNum, Qhal_gpioLevel_e *level)
{

    if ((QHAL_GPIO_TYPE_A != type) || (gpioNum >= QHAL_GPIO_NUM_MAX) || (NULL == level))
    {
        Qhal_log_output("[GPIO] %s invalid param\n",__func__);
        return OPRT_INVALID_PARM; 
    }
    uint32_t getLecvel = 0;
    if(QL_GPIO_SUCCESS != ql_gpio_get_level(gpioNum, &getLecvel))
    {
        return OPRT_COM_ERROR;
    }
    if(0 != getLecvel && 1 != getLecvel)
    {
        return OPRT_COM_ERROR;
    }
    *level = (getLecvel == 1) ? QHAL_GPIO_LEVEL_HIGH: QHAL_GPIO_LEVEL_LOW;
    return OPRT_OK;
}

