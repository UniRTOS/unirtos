/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : the implements of md5
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/

#ifndef __QUOS_MD5_H__
#define __QUOS_MD5_H__

#include "qhal_types.h"
#include "qhal_sdk_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define QUOS_MD5_DIGEST_LENGTH (16)

	typedef struct
	{
		quint32_t count[2]; /* message length in bits, lsw first */
		quint32_t abcd[4];	/* digest buffer */
		quint8_t buf[64];	/* accumulate block */
	} Quos_md5State_t;

	/**
	 * @brief : md5 context init
	 * @param [out] pms: md5 context pointer
	 * @return : void
	 * @note: none
	 */
	void Quos_md5Init(Quos_md5State_t *pms);

	/**
	 * @brief : set md5 data
	 * @param [in] pms: md5 context pointer
	 * @param [in] data: data
	 * @param [in] nbytes: data len
	 * @return : void
	 * @note: none
	 */
	void Quos_md5Append(Quos_md5State_t *pms, const quint8_t *data, quint32_t nbytes);

	/**
	 * @brief : get md5 result
	 * @param [in] pms: md5 context pointer
	 * @param [out] digest: hash value, 16 bytes
	 * @return : void
	 * @note: none
	 */
	void Quos_md5Finish(Quos_md5State_t *pms, quint8_t digest[QUOS_MD5_DIGEST_LENGTH]);

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_MD5_H__ */
