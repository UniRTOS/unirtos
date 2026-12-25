/*************************************************************************
** @author : larry.chen
** @version : 0.0.1
** @date : 2023.03.21
** @brief : the implements of binding process
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_BIND_H__
#define __QTH_BIND_H__

#include "qth_link.h"
#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

/**
** @brief: bind init
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_bindInit(void);

/**
** @brief: set binding time
** @param [in] sec: binding time, uint millisecond, if timeout don't report bindingcode/bindingsecrt to DMP
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_bindSetBindingTime(quint32_t msec);

/**
** @brief: generate bindingcode
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: after generate success will save to flash
**/
oprt_ret Qth_bindGenBindingcode(void);

/**
** @brief: generate bindingsecret
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: after generate success will save to flash
**/
oprt_ret Qth_bindGenBindingsecret(void);

/**
** @brief: calc bindingkey
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: bindingkey = SHA256({pk}{ps}{dk}{bindingSecret})[0:15]
**/
oprt_ret Qth_bindCalcBindingkey(void);

/**
** @brief: start report binding info
** @param [in]: none
** @return: OPRT_OK on success. Others on error, please refer to qth_errorCode.h
** @note: none
**/
oprt_ret Qth_bindStartReport(void);

/**
** @brief: recv binding response command
** @param [in] chlAttr: channel attr
** @param [in] devAttr: device attr
** @param [in] pkgId: pkgId
** @param [in] payload: data
** @param [in] payloadLen: data len
** @return: none
** @note: none
**/
void Qth_bindRecvBindingResp(Qth_linkChlAttr_t *chlAttr, Qth_linkDevAttr_t *devAttr, quint16_t pkgId, quint8_t *payload, quint16_t payloadLen);

#ifdef __cplusplus
}
#endif

#endif /* __QTH_BIND_H__ */
