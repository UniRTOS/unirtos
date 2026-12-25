/*************************************************************************
** @author : larry.chen
** @version : 0.0.1
** @date : 2023.03.03
** @brief : the define of types
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QHAL_TYPES_H__
#define __QHAL_TYPES_H__

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdarg.h>
#include <math.h>

#define QHAL_MODEL_TYPE "FCM665D"

#define UNUSED(x)   (void)(x)

#define quint8_t    unsigned char
#define qint8_t     signed char
#define quint16_t   unsigned short
#define qint16_t    signed short
#define quint32_t   unsigned int
#define qint32_t    signed int
#define quint64_t   unsigned long long
#define qint64_t    signed long long
#define pointer_t   long int

#define PRINTF_FD       "%d"

#define FUNCTION_ATTR_WEAK   __attribute__((weak))
typedef enum
{
    FALSE = 0,
    TRUE = 1
} qbool;

typedef qint32_t    oprt_ret;  // error value defined in errorCode.h

#define HAL_SPRINTF 			sprintf
#define HAL_SNPRINTF 			snprintf
#define HAL_VSNPRINTF 			vsnprintf
#endif

