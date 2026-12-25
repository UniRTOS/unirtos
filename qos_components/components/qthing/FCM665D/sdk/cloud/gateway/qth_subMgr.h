/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.09.12
** @brief : the implements of gateway manage
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/
#ifndef __QTH_SUBMGR_H__
#define __QTH_SUBMGR_H__

#include "qth_subDev.h"
#include "quos_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

#if (1 == CONFIG_CLOUD_ENABLE_GATEWAY)

/**
** @brief : sub-device manager module init
** @param : none
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_subMgrInit(void);

/**
** @brief : create sub-device nodes
** @param [in] pk : product key
** @param [in] ps : product secret
** @param [in] dk : device key
** @return : sub-device nodes
** @note: none
**/
Qth_subDev_t *Qth_subMgrCreate(const char *pk, const char *ps, const char *dk);

/**
** @brief : delete sub-device nodes
** @param [in] subDev : sub-device node
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_subMgrDelete(Qth_subDev_t *subDev);

/**
** @brief : clear all sub-device node
** @param : none
** @return : none
** @note: none
**/
void Qth_subMgrClear(void);

/**
** @brief : use pk and dk to find the sub-device node
** @param [in] pk : product key
** @param [in] dk : device key
** @return : sub-device node
** @note: none
**/
Qth_subDev_t *Qth_subMgrFindByPkDk(const char *pk, const char *dk);

/**
** @brief : use device attr to find the sub-device node
** @param [in] devAttr : device attr
** @return : sub-device node
** @note: none
**/
Qth_subDev_t *Qth_subMgrFindByDevAttr(Qth_linkDevAttr_t *devAttr);

/**
** @brief : Check if the sub-device exists
** @param [in] subDev : sub-device node
** @return : Return TRUE if it exists, return FALSE if it does not exist
** @note: none
**/
qbool Qth_subMgrIsExist(Qth_subDev_t *subDev);

/**
** @brief : Check if the sub-device online
** @param [in] subDev : sub-device node
** @return : Return TRUE if it online, return FALSE if it does offline
** @note: none
**/
qbool Qth_subMgrIsOnline(Qth_subDev_t *subDev);

/**
** @brief :set the sub-device current status
** @param [in] subDev : sub-device node
** @param [in] status : current status
** @return : OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_subMgrSetStatus(Qth_subDev_t *subDev, Qth_subDevStatus_e status);

#endif /* CONFIG_CLOUD_ENABLE_GATEWAY */

#ifdef __cplusplus
}
#endif

#endif /* __QTH_SUBMGR_H__ */
