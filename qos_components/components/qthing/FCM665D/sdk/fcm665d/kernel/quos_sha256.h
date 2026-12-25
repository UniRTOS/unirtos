/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : the implements of sha256
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/

#ifndef __QUOS_SHA256_H__
#define __QUOS_SHA256_H__
#include "qhal_types.h"
#include "qhal_sdk_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define QUOS_SHA256_DIGEST_LENGTH (32)
#define QUOS_SHA256_KEY_IOPAD_SIZE (64)

	typedef struct
	{
		quint32_t total[2];	 /*!< number of bytes processed  */
		quint32_t state[8];	 /*!< intermediate digest state  */
		quint8_t buffer[64]; /*!< data block being processed */
		qbool is224;		 /*!< 0 => SHA-256, else SHA-224 */
		quint8_t k_opad[QUOS_SHA256_KEY_IOPAD_SIZE];
		qbool isHmac;
	} Quos_sha256Ctx_t;

	/**
	 * @brief : sha256 context init
	 * @param [out] ctx: sha256 context pointer
	 * @return : void
	 * @note: none
	 */
	void Quos_sha256Init(Quos_sha256Ctx_t *ctx);

	/**
	 * @brief : set sha256 key
	 * @param [in] ctx: sha256 context pointer
	 * @param [in] key: key
	 * @param [in] key_len: key len
	 * @return : void
	 * @note: none
	 */
	void Quos_sha256Key(Quos_sha256Ctx_t *ctx, quint8_t *key, quint8_t key_len);

	/**
	 * @brief : set sha256 data
	 * @param [in] ctx: sha256 context pointer
	 * @param [in] input: data
	 * @param [in] ilen: data len
	 * @return : void
	 * @note: none
	 */
	void Quos_sha256Update(Quos_sha256Ctx_t *ctx, const quint8_t *input, quint32_t ilen);

	/**
	 * @brief : get sha256 result
	 * @param [in] ctx: sha256 context pointer
	 * @param [out] output: hash value, 32 bytes
	 * @return : void
	 * @note: none
	 */
	void Quos_sha256Finish(Quos_sha256Ctx_t *ctx, quint8_t output[QUOS_SHA256_DIGEST_LENGTH]);

	/**
	 * @brief : get sha256 hmac
	 * @param [in] key: key
	 * @param [in] keyLen: key len
	 * @param [in] data: data
	 * @param [out] hmacData: hmac value, 32 bytes
	 * @return : void
	 * @note: none
	 */
	void Quos_sha256StringToHmac(const char *key,quint32_t keyLen,const char *data,quint8_t *hmacData);


#ifdef __cplusplus
}
#endif

#endif /* _QUOS_SHA256_H__ */
