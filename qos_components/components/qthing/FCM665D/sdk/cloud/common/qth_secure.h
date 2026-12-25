/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.03.07
** @brief : the implements of secure
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_SECURE_H__
#define __QTH_SECURE_H__

#include "qhal_types.h"
#include "quos_config.h"
#ifdef __cplusplus
extern "C"
{
#endif

#if(1 == CONFIG_CLOUD_ENABLE_QUECTEL) //公有云
/**
** @brief: Generate connection signature information
** @param [in] ps: Product secret
** @param [in] ds: Device secret
** @param [in] len: Random number
** @return: Signature information
** @note: The memory of the return value is allocated by malloc, remember to free the memory after use
**/
char *Qth_secureGenConnSign(const char *ps, const char *ds, const char *random);

/**
** @brief: Generate authorization signature information
** @param [in] ps: Product secret
** @param [in] ds: Device information
** @param [in] len: Random number
** @return: Signature information
** @note: The memory of the return value is allocated by malloc, remember to free the memory after use
**/
char *Qth_secureGenAuthSign(const char *ps, const char *dk, const char *random);

#endif
/**
** @brief: Generate ciphertext
** @param [in] pk: Product information
** @param [in] ps: Product secret
** @param [in] dk: Device information
** @param [in] ds: Device secret
** @param [in] action: Connection type
** @return: Ciphertext
** @note: The memory of the return value is allocated by malloc, remember to free the memory after use
**/
char *Qth_secureGenPassword(const char *pk, const char *ps, const char *dk, const char *ds, quint8_t action);

/**
** @brief: Decrypt and extract device key
** @param [in] ps: Product secret
** @param [in] encryData: Encrypted data
** @param [in] len: Length of encrypted data
** @return: Decrypted device key
** @note: The memory of the return value is allocated by malloc, remember to free the memory after use
**/
char *Qth_secureDecodeDsInfo(const char *ps, const quint8_t *encryData, quint32_t len);

/**
** @brief: Decrypt and extract session key
** @param [in] ds: Device secret
** @param [in] encryData: Encrypted data
** @param [in] len: Length of encrypted data
** @return: Decrypted session key
** @note: The memory of the return value is allocated by malloc, remember to free the memory after use
**/
char *Qth_secureDecodeSessionKey(const char *ds, const quint8_t *encryData, quint32_t len);


#ifdef __cplusplus
}
#endif

#endif /* __QTH_SECURE_H__ */


