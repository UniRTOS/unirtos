/*************************************************************************
** @author : champen.peng
** @version : 0.0.1
** @date : 2023.03.08
** @brief : Cloud-active provisioning
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_DMPSET_H__
#define __QTH_DMPSET_H__

#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif
#define CONFIG_CLOUD_ENABLE_CLOUDSET 1
#if (1 == CONFIG_CLOUD_ENABLE_CLOUDSET)
/**
** @brief : handle dmpSet
** @param [in] : ttlvHead : data that recv from DMP 
** @return : none
** @note: none
**/
void Qth_dmpSetPlatformCfg(void *ttlvHead);
/**
** @brief : judge dmpSet running status.
** @param [in] : info : product info
** @return : TRUE: status is running;FALSE: status is not running.
** @note: none
**/
qbool Qth_dmpSetIsRunning(void **info);
/**
** @brief : delete product info temp.
** @param [in] : isSave : TRUE: save to flash;FALSE:not save
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_dmpSetProductInfoDel(qbool isSave);

#endif
#ifdef __cplusplus
}
#endif

#endif /* __QTH_DMPSET_H__ */
