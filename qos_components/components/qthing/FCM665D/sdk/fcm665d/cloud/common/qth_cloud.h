/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.03.08
** @brief : the implements of DMP
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_DMP_H__
#define __QTH_DMP_H__

#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef enum
{
    QTH_DEV_RUN_IDLE = 0,
    QTH_DEV_RUN_INIT = 1,
    QTH_DEV_RUN_START = 2,
} Qth_devRunStatue_e;

/**
** @brief : init all components
** @param [in] : none
** @param [out] : none
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: this API should call first before any other DMP functions
**/
oprt_ret Qth_devInit(void);

/**
** @brief : start process
** @param [in] : none
** @param [out] : none
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: if exist ssid/pwd info, will connect router, otherwise, start ble adv and enter netcfg status
**/
oprt_ret Qth_devStart(void);

/**
** @brief : stop process
** @param [in] : none
** @param [out] : none
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_devStop(void);

/**
** @brief : get dev dmp status 
** @param [in] : none
** @param [out] : none
** @return : dev status 
** @note: none
**/
Qth_devRunStatue_e Qth_devGetRunStatus(void);
quint32_t Quos_kernelTask(void);
#ifdef __cplusplus
}
#endif

#endif /* __QTH_DMP_H__ */
