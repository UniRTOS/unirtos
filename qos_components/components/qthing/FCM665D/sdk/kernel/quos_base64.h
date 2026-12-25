/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : the implements of base64
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/

#ifndef __QUOS_BASE64_H__
#define __QUOS_BASE64_H__
#include "qhal_types.h"
#include "qhal_sdk_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define QUOS_BASE64_DSTDATA_LEN(SRCLEN) (((SRCLEN + 2) / 3 << 2) + 1)

	/**
	 * @brief Encrypts data using Base64 encoding.
	 *
	 * Base64 encryption converts binary data into a string consisting of ASCII characters.
	 * This function takes a source data array of a specified length, and outputs the Base64 encoded result into a destination data array.
	 *
	 * @param srcData Pointer to the source data array to be encrypted.
	 * @param srcLen Length of the source data array.
	 * @param dstData Pointer to the destination data array where the encrypted result is stored.
	 * @return quint32_t Returns the length of the encrypted data.
	 */
	quint32_t Quos_base64Encrypt(const quint8_t *srcData, quint32_t srcLen, quint8_t *dstData);

	/**
	 * @brief Decrypts data encoded with MIME base64 encoding.
	 *
	 * This function takes the source data encoded in base64 format and decrypts it into the destination data buffer.
	 * It is designed to handle the base64 decoding process, converting the encoded data back to its original form.
	 *
	 * @param srcData Pointer to the source data buffer encoded in base64 format.
	 * @param srcLen Length of the source data buffer.
	 * @param dstData Pointer to the destination data buffer, where the decrypted data will be stored.
	 * @return quint32_t Returns the length of the decrypted data.
	 */
	quint32_t Quos_base64Decrypt(const quint8_t *srcData, quint32_t srcLen, quint8_t *dstData);

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_BASE64_H__ */
