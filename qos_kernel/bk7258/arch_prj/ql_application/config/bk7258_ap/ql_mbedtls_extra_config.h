#ifndef QL_MBEDTLS_EXTRA_CONFIG_H
#define QL_MBEDTLS_EXTRA_CONFIG_H

/* Extend the BK7258 software configuration without changing the TLS buffer sizes. */
#define MBEDTLS_DES_C
#define MBEDTLS_PKCS1_V21

/* PSA Crypto API and deterministic ECDSA. */
#define MBEDTLS_PSA_CRYPTO_C
#define MBEDTLS_HMAC_DRBG_C
#define MBEDTLS_ECDSA_DETERMINISTIC

#define MBEDTLS_ECP_DP_SECP256K1_ENABLED
#define MBEDTLS_ECP_DP_SECP521R1_ENABLED
#define MBEDTLS_ECP_DP_CURVE25519_ENABLED
#define MBEDTLS_ECP_DP_CURVE448_ENABLED

#define MBEDTLS_SHA224_C
#define MBEDTLS_SHA384_C
#define MBEDTLS_SHA512_C
#define MBEDTLS_SHA3_C

/* Additional Mbed TLS settings for QThing. */
#if !CONFIG_FULL_MBEDTLS
#if defined(CONFIG_QCM_VTLS_FUNC)

/* The original VTLS branch omitted NIST key wrap and let Mbed TLS choose
 * its default fixed-point optimization instead of forcing it to zero. */
#undef MBEDTLS_NIST_KW_C
#undef MBEDTLS_ECP_FIXED_POINT_OPTIM

#define MBEDTLS_MPI_MAX_SIZE 2048

/* Key exchanges used by the VTLS configuration, including PSK. */
#define MBEDTLS_KEY_EXCHANGE_DHE_RSA_ENABLED
#define MBEDTLS_KEY_EXCHANGE_RSA_ENABLED
#define MBEDTLS_KEY_EXCHANGE_ECDH_RSA_ENABLED
#define MBEDTLS_KEY_EXCHANGE_ECDH_ECDSA_ENABLED
#define MBEDTLS_KEY_EXCHANGE_PSK_ENABLED
#define MBEDTLS_KEY_EXCHANGE_DHE_PSK_ENABLED
#define MBEDTLS_KEY_EXCHANGE_RSA_PSK_ENABLED
#define MBEDTLS_KEY_EXCHANGE_ECDHE_PSK_ENABLED

#define MBEDTLS_DHM_C
#define MBEDTLS_POLY1305_C
#define MBEDTLS_CHACHA20_C
#define MBEDTLS_CAMELLIA_C
#define MBEDTLS_ARC4_C
#define MBEDTLS_MD_C

/* Preserve the VTLS session and protocol settings from the SDK branch. */
#define MBEDTLS_SSL_ENCRYPT_THEN_MAC
#define MBEDTLS_SSL_EXTENDED_MASTER_SECRET
#define MBEDTLS_SSL_SESSION_TICKETS
#define MBEDTLS_SSL_KEEP_PEER_CERTIFICATE
#define MBEDTLS_SSL_RENEGOTIATION
#define MBEDTLS_SSL_SRV_C
#define MBEDTLS_SSL_PROTO_TLS1
#define MBEDTLS_SSL_PROTO_TLS1_1

#if CONFIG_MBEDTLS_TEST
#define MBEDTLS_SELF_TEST
#endif

#else /* CONFIG_QCM_VTLS_FUNC */

/* The minimal configuration without VTLS supports certificate requests. */
#define MBEDTLS_X509_CSR_PARSE_C
#define MBEDTLS_X509_CREATE_C
#define MBEDTLS_X509_CSR_WRITE_C

#endif /* CONFIG_QCM_VTLS_FUNC */
#endif /* !CONFIG_FULL_MBEDTLS */

#endif /* QL_MBEDTLS_EXTRA_CONFIG_H */
