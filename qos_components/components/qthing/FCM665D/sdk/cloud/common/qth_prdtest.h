/*************************************************************************
** @author : brian.zou
** @version : 0.0.1
** @date : 2024.11.15
** @brief : the implements of prduct cmd function
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_PRDTEST_H__
#define __QTH_PRDTEST_H__

#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif
#if(1 == CONFIG_CLOUD_ENABLE_PRDTEST)



/**
 * @brief: Initialize the product test module
 * @param [in] None
 * @return: Operation result, 0 indicates success, non-0 indicates failure
 * @note: This function must be called before any tests to ensure all test functions work properly
 */
oprt_ret Qth_prdtestInit(void);


#endif


#ifdef __cplusplus
}
#endif

#endif /* __QTH_SECURE_H__ */


