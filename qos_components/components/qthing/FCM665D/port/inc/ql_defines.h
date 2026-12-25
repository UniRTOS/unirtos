/**
 * @file ql_platform.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2023-04-25
 * 
 * @copyright Copyright (c) 2023
 * 
 */
#ifndef _QL_PLATFORM_H
#define _QL_PLATFORM_H

//stand libs include  files
#include<string.h>
#include<stdlib.h>
#include<stdio.h>
#include<stdarg.h>

//platform libs include files
#include <common/bk_include.h>
#include <common/bk_assert.h>
#include <common/bk_generic.h>
#include <common/bk_err.h>
#include <common/bk_kernel_err.h>
#include <common/bk_compiler.h>

/**FreeRTOS*/
#include "FreeRTOS.h"
#include "task.h"

//gpio
#include <driver/gpio.h>
#include <gpio_driver.h>
#include <driver/hal/hal_gpio_types.h>

//i2c

#include <driver/i2c.h>
//#include "ql_i2c.h"
#include "ql_assert.h"
#include "driver/hal/hal_i2c_types.h"

//spi
#include <driver/spi.h>
#include <driver/dma.h>
#include <driver/qspi.h>

//I2S
#include <driver/i2s.h>

//OS
#include "os/mem.h"

//defines
#define QL_LOG_ON_ERR(_x) do {\
	bk_err_t _err = (_x);\
	if (_err != BK_OK) {\
		BK_LOGE("error", "%s %d: ret=-0x%x\n", __FUNCTION__, __LINE__, -_err);\
        return BK_FAIL;\
	}\
} while(0)

#define QL_LOG_ON_ERR_VOID(_x) do {\
	bk_err_t _err = (_x);\
	if (_err != BK_OK) {\
		BK_LOGE("error", "%s %d: ret=-0x%x\n", __FUNCTION__, __LINE__, -_err);\
        return ;\
	}\
} while(0)

#define QL_DEV_ENABLE          1    // enable  device
#define QL_DEV_DISABLE         0    // disable device

#endif
