/*************************************************************************
** @version : 0.0.1
** @date : 2023.03.02
** @brief : the implements of driver dependent definitions
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/
#ifndef __QHAL_DRIVER_DEFINE_H__
#define __QHAL_DRIVER_DEFINE_H__
#include "qhal_types.h"
#ifdef __cplusplus
extern "C"
{
#endif

/*******************************************************************************
                                    qhal_gpio
*******************************************************************************/
typedef enum
{
    QHAL_GPIO_NUM_0 = 0,  
    QHAL_GPIO_NUM_1,  
    QHAL_GPIO_NUM_2,  
    QHAL_GPIO_NUM_3,  
    QHAL_GPIO_NUM_4,  
    QHAL_GPIO_NUM_5,  
    QHAL_GPIO_NUM_6,  
    QHAL_GPIO_NUM_7,  
    QHAL_GPIO_NUM_8,  
    QHAL_GPIO_NUM_9,  
    QHAL_GPIO_NUM_10 = 10, 
    QHAL_GPIO_NUM_11, 
    QHAL_GPIO_NUM_12, 
    QHAL_GPIO_NUM_13, 
    QHAL_GPIO_NUM_14, 
    QHAL_GPIO_NUM_15, 
    QHAL_GPIO_NUM_16, 
    QHAL_GPIO_NUM_17, 
    QHAL_GPIO_NUM_18, 
    QHAL_GPIO_NUM_19= 19, 
    QHAL_GPIO_NUM_20, 
    QHAL_GPIO_NUM_21, 
    QHAL_GPIO_NUM_22, 
    QHAL_GPIO_NUM_23, 
    QHAL_GPIO_NUM_24, 
    QHAL_GPIO_NUM_25 = 25, 
    QHAL_GPIO_NUM_MAX,
} Qhal_gpioNum_e;

typedef enum
{
    QHAL_GPIO_TYPE_A, /* GPIO Type A (gpio0-25)*/ 
    QHAL_GPIO_TYPE_MAX,
} Qhal_gpioType_e;  

#define Qhal_gpioType_t quint16_t
#define Qhal_gpioNum_t quint16_t

/*******************************************************************************
                                    qhal_adc
*******************************************************************************/
#define ADC_DEV_NUM 1
#define ADC_DEV_CHANNEL_SUM 6

#define ADC_REGISTER_VAL_MAX 4096
#define ADC_VOLTAGE_MAX 2400 /* mv */

/**
** @brief adc sample type
**/
typedef enum
{
    QHAL_ADC_NUM_0 = 0, /* ADC 0 */
    QHAL_ADC_NUM_1 = 1, /* ADC 1 */
    QHAL_ADC_NUM_2 = 2, /* ADC 2 */
    QHAL_ADC_NUM_3 = 3, /* ADC 3 */
    QHAL_ADC_NUM_4 = 4, /* ADC 4 */
    QHAL_ADC_NUM_5 = 5, /* ADC 5 */
    QHAL_ADC_NUM_6 = 6, /* ADC 6 */
    QHAL_ADC_NUM_MAX,
} Qhal_adcNum_e;


/*******************************************************************************
                                    qhal_uart
*******************************************************************************/
/**
** @brief uart type
**/
typedef enum
{
    QHAL_UART_NUM_1 = 1, /* UART 1 ,uart 0为日志口，已经占用*/
    QHAL_UART_NUM_2 = 2,
    QHAL_UART_NUM_MAX,
} Qhal_uartNum_e;

/*******************************************************************************
                                    qhal_i2c
*******************************************************************************/
/**
** @brief i2c num
**/
typedef enum
{
    QHAL_I2C_NUM_1 = 1, /* SDA:GPIO25 SCL:GPIO2 */
    QHAL_I2C_NUM_MAX,
} Qhal_i2cNum_e;

/*******************************************************************************
                                    qhal_i2s
*******************************************************************************/
/**
** @brief i2s num
**/
typedef enum
{
    QHAL_I2S_NUM_0 = 0, /*!< I2S port 0 */
    QHAL_I2S_NUM_1 = 1, /*!< I2S port 1 */
    QHAL_I2S_NUM_MAX,   /*!< I2S port max */
} Qhal_i2sNum_e;

/*******************************************************************************
                                    qhal_spi
*******************************************************************************/
/**
** @brief spi mode
**/
typedef enum
{
    QHAL_SPI_NUM_0, /* SPI 0 */
    QHAL_SPI_NUM_1, /* SPI 1 */
    QHAL_SPI_NUM_2, /* SPI 2 */
    QHAL_SPI_NUM_3, /* SPI 3 */
    QHAL_SPI_NUM_4, /* SPI 4 */
    QHAL_SPI_NUM_5, /* SPI 5 */
    QHAL_SPI_NUM_MAX,
} Qhal_spiNum_e;

/*******************************************************************************
                                    qhal_pwm
*******************************************************************************/
/**
** @brief PWM flag
**
**/
typedef enum
{
    QHAL_PWM_NUM_0, /* PWM 0*/
    QHAL_PWM_NUM_1, /* PWM 1*/
    QHAL_PWM_NUM_2, /* PWM 2*/
    QHAL_PWM_NUM_3, /* PWM 3*/
    QHAL_PWM_NUM_4, /* PWM 4*/
    QHAL_PWM_NUM_5, /* PWM 5*/
    QHAL_PWM_NUM_MAX,
} Qhal_pwmNum_e;

/*******************************************************************************
                                    qhal_sdio
*******************************************************************************/
/**
** @brief sdio num
**/
typedef enum
{
    QHAL_SDIO_NUM_0, /* SDIO 0 */
    QHAL_SDIO_NUM_1, /* SDIO 1 */
    QHAL_SDIO_NUM_MAX,
} Qhal_sdioNum_e;

/*******************************************************************************
                                    qhal_timer
*******************************************************************************/
/**
** @brief timer num
**/
typedef enum
{
    QHAL_TIMER_NUM_0, /* TIMER 0 */
    QHAL_TIMER_NUM_1, /* TIMER 1 */
    QHAL_TIMER_NUM_2, /* TIMER 2 */
    QHAL_TIMER_NUM_MAX,
} Qhal_timerNum_e;

#define QHAL_TIMER_NUM_SWDT  QHAL_TIMER_NUM_1

/*******************************************************************************
                                    qhal_flash
*******************************************************************************/

#ifdef __cplusplus
}
#endif
#endif /*__QHAL_DRIVER_DEFINE_H__ */


