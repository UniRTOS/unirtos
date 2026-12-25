/**
 * @file qhal_gpio.h
 * @version 0.0.1
 * @date 2023.03.08
 * @brief GPIO HAL driver interface
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_GPIO_H__
#define __QHAL_GPIO_H__

#include "qhal_types.h"
#include "qhal_driver_define.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Represents the logic level of a GPIO pin.
     */
    typedef enum
    {
        QHAL_GPIO_LEVEL_LOW = 0, /**< Low voltage level (typically 0V) */
        QHAL_GPIO_LEVEL_HIGH,    /**< High voltage level (typically VCC) */
    } Qhal_gpioLevel_e;

    /**
     * @brief Defines the direction of a GPIO pin.
     */
    typedef enum
    {
        QHAL_GPIO_INPUT = 0, /**< Pin configured as input */
        QHAL_GPIO_OUTPUT,    /**< Pin configured as output */
    } Qhal_gpioDrct_e;

    /**
     * @brief Specifies the mode of a GPIO pin.
     */
    typedef enum
    {
        QHAL_GPIO_PULLUP = 0,       /**< Internal pull-up resistor enabled (for input) */
        QHAL_GPIO_PULLDOWN,         /**< Internal pull-down resistor enabled (for input) */
        QHAL_GPIO_HIGH_IMPEDANCE,   /**< High impedance state, no pull resistor (for input) */
        QHAL_GPIO_FLOATING,         /**< Floating state, no pull resistor (for input) */
        QHAL_GPIO_PUSH_PULL,        /**< Push-pull output configuration (for output) */
        QHAL_GPIO_OPENDRAIN,        /**< Open-drain output configuration (for output) */
        QHAL_GPIO_OPENDRAIN_PULLUP, /**< Open-drain output with internal pull-up (for output) */
    } Qhal_gpioMode_e;

    /**
     * @brief Defines the types of interrupts that can be triggered by a GPIO pin.
     */
    typedef enum
    {
        QHAL_GPIO_IRQ_RISE = 0,  /**< Rising edge interrupt */
        QHAL_GPIO_IRQ_FALL,      /**< Falling edge interrupt */
        QHAL_GPIO_IRQ_RISE_FALL, /**< Both rising and falling edge interrupt */
        QHAL_GPIO_IRQ_LOW,       /**< Low-level interrupt */
        QHAL_GPIO_IRQ_HIGH,      /**< High-level interrupt */
    } Qhal_gpioIrq_e;

    /**
     * @brief Configuration structure for a GPIO pin.
     */
    typedef struct
    {
        Qhal_gpioMode_e mode;   /**< GPIO mode (pull-up, pull-down, push-pull, etc.) */
        Qhal_gpioDrct_e direct; /**< GPIO direction (input or output) */
        Qhal_gpioLevel_e level; /**< Initial output level if configured as output */
    } Qhal_gpioCfg_t;

    /**
     * @brief Prototype for GPIO interrupt callback functions.
     * @param[in] event Interrupt event type (see Qhal_gpioIrq_e)
     */
    typedef void (*Qhal_gpioIrqCb_f)(int event);

    /**
     * @brief Configuration structure for GPIO interrupts.
     */
    typedef struct
    {
        Qhal_gpioIrq_e mode; /**< Type of interrupt (rising edge, falling edge, etc.) */
        Qhal_gpioIrqCb_f cb; /**< Callback function to be invoked on interrupt */
        void *arg;           /**< Optional argument passed to the callback */
    } Qhal_gpioIrq_t;

    /**
     * @brief Initializes a GPIO pin with the specified configuration.
     * @param[in] type GPIO type (port identifier)
     * @param[in] gpioNum GPIO pin ID, starting from 0
     * @param[in] cfg Pointer to the GPIO configuration structure
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function must be called before any other GPIO operations on the pin.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_gpio_init(Qhal_gpioType_t type, Qhal_gpioNum_t gpioNum, const Qhal_gpioCfg_t *cfg);

    /**
     * @brief Deinitializes a GPIO pin, releasing its resources.
     * @param[in] type GPIO type (port identifier)
     * @param[in] gpioNum GPIO pin ID, starting from 0
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function should be called when the GPIO pin is no longer needed.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_gpio_deinit(Qhal_gpioType_t type, Qhal_gpioNum_t gpioNum);

    /**
     * @brief Writes a logic level to a GPIO pin configured as output.
     * @param[in] type GPIO type (port identifier)
     * @param[in] gpioNum GPIO pin ID, starting from 0
     * @param[in] level GPIO output level value (QHAL_GPIO_LEVEL_LOW or QHAL_GPIO_LEVEL_HIGH)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function has no effect if the pin is configured as input.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_gpio_write(Qhal_gpioType_t type, Qhal_gpioNum_t gpioNum, Qhal_gpioLevel_e level);

    /**
     * @brief Reads the current logic level of a GPIO pin configured as input.
     * @param[in] type GPIO type (port identifier)
     * @param[in] gpioNum GPIO pin ID, starting from 0
     * @param[out] level Pointer to store the GPIO input level
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function is only valid for pins configured as input.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_gpio_read(Qhal_gpioType_t type, Qhal_gpioNum_t gpioNum, Qhal_gpioLevel_e *level);
    /**
     * @brief Enables the interrupt for a specified GPIO pin.
     * @param[in] type GPIO type (port identifier)
     * @param[in] gpioNum GPIO pin ID, starting from 0
     * @param[in] cfg Pointer to the GPIO interrupt configuration structure
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function enables the interrupt after it has been initialized.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_gpio_irq_enable(Qhal_gpioType_t type, Qhal_gpioNum_t gpioNum, const Qhal_gpioIrq_t *cfg);

    /**
     * @brief Disables the interrupt for a specified GPIO pin.
     * @param[in] type GPIO type (port identifier)
     * @param[in] gpioNum GPIO pin ID, starting from 0
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function disables the interrupt without deinitializing it.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_gpio_irq_disable(Qhal_gpioType_t type, Qhal_gpioNum_t gpioNum);

    /**
     * @brief Enables sleep mode for the GPIO interrupt.
     * @param[in] type GPIO type (port identifier)
     * @param[in] gpioNum GPIO pin ID, starting from 0
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This function is used to configure the GPIO interrupt to wake up the system from sleep mode.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_gpio_irq_enbaleSleep(Qhal_gpioType_t type, Qhal_gpioNum_t gpioNum);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __QHAL_GPIO_H__ */