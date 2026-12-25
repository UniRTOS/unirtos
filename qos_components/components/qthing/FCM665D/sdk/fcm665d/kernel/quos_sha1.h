/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : the implements of sha1
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/

#ifndef __QUOS_SHA1_H__
#define __QUOS_SHA1_H__

#include "qhal_types.h"
#include "qhal_sdk_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define QUOS_SHA1_DIGEST_LENGTH (20)
#define QUOS_SHA1_KEY_IOPAD_SIZE (64)

	typedef struct
	{
		quint32_t total[2];	 /*!< number of bytes processed  */
		quint32_t state[5];	 /*!< intermediate digest state  */
		quint8_t buffer[64]; /*!< data block being processed */
		quint8_t k_opad[QUOS_SHA1_KEY_IOPAD_SIZE];
		qbool isHmac;
	} Quos_sha1Ctx_t;

	/**
	 * @brief : sha1 context init
	 * @param [out] ctx: sha1 context pointer
	 * @return : void
	 * @note: none
	 */
	void Quos_sha1Init(Quos_sha1Ctx_t *ctx);

	/**
	 * @brief : set sha1 key
	 * @param [in] ctx: sha1 context pointer
	 * @param [in] key: key
	 * @param [in] key_len: key len
	 * @return : void
	 * @note: none
	 */
	void Quos_sha1Key(Quos_sha1Ctx_t *ctx, quint8_t *key, quint8_t key_len);

	/**
	 * @brief : set sha1 data
	 * @param [in] ctx: sha1 context pointer
	 * @param [in] input: data
	 * @param [in] ilen: data len
	 * @return : void
	 * @note: none
	 */
	void Quos_sha1Update(Quos_sha1Ctx_t *ctx, const quint8_t *input, quint32_t ilen);

	/**
	 * @brief : get sha1 result
	 * @param [in] ctx: sha1 context pointer
	 * @param [out] output: hash value, 20 bytes
	 * @return : void
	 * @note: none
	 */
	void Quos_sha1Finish(Quos_sha1Ctx_t *ctx, quint8_t output[QUOS_SHA1_DIGEST_LENGTH]);

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_SHA1_H__ */
