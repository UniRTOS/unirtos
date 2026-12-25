/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : the implements of aes
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/

#ifndef __QUOS_AES_H__
#define __QUOS_AES_H__

#include "qhal_types.h"
#include "qhal_sdk_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define QUOS_AES128 1
	/*#define QUOS_AES192 1 */
	/*#define QUOS_AES256 1 */

#define QUOS_AES_BLOCKLEN 16 /*Block length in bytes AES is 128b block only */

#if defined(QUOS_AES256) && (1 == QUOS_AES256)
#define QUOS_AES_KEYLEN 32
#define QUOS_AES_keyExpSize 240
#elif defined(QUOS_AES192) && (1 == QUOS_AES192)
#define QUOS_AES_KEYLEN 24
#define QUOS_AES_keyExpSize 208
#else
#define QUOS_AES_KEYLEN 16 /* Key length in bytes */
#define QUOS_AES_keyExpSize 176
#endif

	typedef struct
	{
		quint8_t RoundKey[QUOS_AES_keyExpSize];
		quint8_t Iv[QUOS_AES_BLOCKLEN];
	} Quos_aesCtx_t;

	/**
	 * @brief Initialize the AES context with a given key.
	 *
	 * This function performs the key expansion operation, preparing the AES context for subsequent encryption or decryption operations.
	 * Key expansion is a critical step in the AES algorithm, transforming the original key into a set of round keys used in each round of encryption/decryption.
	 *
	 * @param ctx Pointer to the AES context, which will be initialized by this function.
	 * @param key Pointer to the encryption/decryption key, whose length is defined by QUOS_AES_KEYLEN.
	 */
	void Quos_aesInitCtx(Quos_aesCtx_t *ctx, const quint8_t key[QUOS_AES_KEYLEN]);

	/**
	 * @brief Initialize the AES context with a specific key and IV (Initialization Vector).
	 *
	 * This function initializes the AES encryption context using the provided key and IV.
	 * It first performs key scheduling to generate the round keys required for the encryption process,
	 * then copies the IV into the context to prepare for the encryption operation.
	 *
	 * @param ctx Pointer to the AES context structure, which will be initialized.
	 * @param key Array containing the encryption key, with a length of QUOS_AES_KEYLEN bytes.
	 * @param iv Array containing the initialization vector, with a length of QUOS_AES_BLOCKLEN bytes.
	 */
	void Quos_aesInitCtxIv(Quos_aesCtx_t *ctx, const quint8_t key[QUOS_AES_KEYLEN], const quint8_t iv[QUOS_AES_BLOCKLEN]);

	/**
	 * @brief Sets the initialization vector (IV) for the AES context.
	 *
	 * This function copies the provided initialization vector (IV) into the AES context structure.
	 * The IV is crucial for AES encryption and decryption operations, particularly in modes that require
	 * an IV to ensure the security and uniqueness of the encryption process.
	 *
	 * @param ctx Pointer to the AES context structure. This structure contains the state and properties needed for AES operations.
	 * @param iv Pointer to the initialization vector. This must be an array of length QUOS_AES_BLOCKLEN, containing the IV.
	 */
	void Quos_aesCtxSetIv(Quos_aesCtx_t *ctx, const quint8_t iv[QUOS_AES_BLOCKLEN]);

	/**
	 * @brief Encrypts data using AES in ECB mode.
	 *
	 * This function takes a context containing the encryption key and the data to be encrypted,
	 * and performs AES encryption in ECB mode on the data. The data is processed block by block,
	 * with each block being encrypted independently using the AES algorithm.
	 *
	 * @param ctx Pointer to the AES context, containing the encryption key information.
	 * @param buf Pointer to the data buffer to be encrypted.
	 * @param length Length of the data to be encrypted, in bytes.
	 * @return quint32_t Returns the total length of the encrypted data, or 0 if the length parameter is 0.
	 */
	quint32_t Quos_aesEcbEncrypt(Quos_aesCtx_t *ctx, quint8_t *buf, quint32_t length);

	/**
	 * @brief Decrypts data using AES ECB mode.
	 *
	 * This function decrypts the input buffer containing ciphertext using the AES algorithm in ECB mode.
	 * It processes the data block by block, with each block length being QUOS_AES_BLOCKLEN bytes.
	 *
	 * @param ctx Pointer to the AES context, containing the key and other information.
	 * @param buf Pointer to the ciphertext buffer to be decrypted.
	 * @param length Length of the ciphertext buffer.
	 */
	void Quos_aesEcbDecrypt(Quos_aesCtx_t *ctx, const quint8_t *buf, quint32_t length);

	/**
	 * @brief Perform AES CBC encryption on a buffer.
	 *
	 * This function uses the AES algorithm in CBC mode to encrypt data in the input buffer.
	 * It works by XORing each block of plaintext with the previous ciphertext block before applying the AES encryption,
	 * and updates the initialization vector (Iv) for the next block operation.
	 *
	 * @param ctx Pointer to the AES context, containing encryption keys and initialization vectors.
	 * @param buf Pointer to the buffer to be encrypted.
	 * @param length Length of the buffer to be encrypted, in bytes.
	 * @return quint32_t The processed buffer length, in bytes.
	 */
	quint32_t Quos_aesCbcEncrypt(Quos_aesCtx_t *ctx, void *buf, quint32_t length);

	/**
	 * @brief Perform AES CBC decryption on the input data.
	 *
	 * This function decrypts the input data using AES CBC mode. It takes a context structure that contains
	 * the encryption key and initialization vector, as well as a buffer containing the encrypted data and its length.
	 *
	 * @param ctx Pointer to the AES context structure, which contains the encryption key and initialization vector.
	 * @param buf Pointer to the buffer containing the encrypted data to be decrypted.
	 * @param length The length of the encrypted data in bytes.
	 */
	void Quos_aesCbcDecrypt(Quos_aesCtx_t *ctx, void *buf, quint32_t length);

	/**
	 * @brief Encrypts or decrypts data using AES in CTR mode.
	 *
	 * This function processes the input data in blocks, using the AES algorithm in Counter (CTR) mode.
	 * In CTR mode, the encryption and decryption operations are the same, and the function uses the IV (Initialization Vector)
	 * as a counter, updating it for each block processed. This method allows for parallel processing of data blocks,
	 * improving efficiency.
	 *
	 * @param ctx Pointer to the AES context, containing the key and IV information.
	 * @param buf Pointer to the buffer containing the data to be encrypted or decrypted.
	 * @param length The length of the data to be processed, in bytes.
	 */
	void Quos_aesCtrXCrypt(Quos_aesCtx_t *ctx, void *buf, quint32_t length);

	/**
	 * Adds AES padding to the source data and copies it to the destination buffer.
	 *
	 * This function calculates the number of bytes needed to pad the source data to make its length a multiple of the AES block length,
	 * then copies the source data to the destination buffer and adds the padding bytes. The value of each padding byte is the number of padding bytes.
	 *
	 * @param dest Pointer to the destination buffer, which must have enough space to accommodate the source data and the padding bytes.
	 * @param src Pointer to the source data buffer.
	 * @param srcLen Length of the source data, in bytes.
	 *
	 * Note: QUOS_AES_BLOCKLEN represents the length of an AES block, which is usually defined as a constant.
	 */
	void Quos_aesPadding(quint8_t *dest, quint8_t *src, quint32_t srcLen);

	/**
	 * Quos_aesPaddingBack function is used to remove the padding from the data after AES decryption.
	 * AES encryption requires the input data length to be an integer multiple of the block length (QUOS_AES_BLOCKLEN).
	 * Therefore, padding may be added during encryption to meet this requirement. This function is used to restore the original data length by removing the padding after decryption.
	 *
	 * @param src Pointer to the decrypted data, which is a byte array.
	 * @param srcLen Length of the decrypted data, in bytes.
	 * @return Returns the length of the data after removing the padding, i.e., the original data length.
	 *
	 * Note: This function first checks if the input data length is a non-zero integer multiple of the AES block length, and whether the padding length is legal.
	 * If the conditions are not met, it is considered that no padding was added, and the original data length is returned directly.
	 * The padding length is determined by the last byte of the decrypted data. The padding length cannot exceed the AES block length or be 0.
	 * After the check, the length of the data after removing the padding is calculated, and the byte at that position is set to '\0' to mark the end.
	 */
	quint32_t Quos_aesPaddingBack(quint8_t *src, quint32_t srcLen);

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_AES_H__ */
