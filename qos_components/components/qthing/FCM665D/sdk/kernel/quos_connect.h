/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : the implements of connect
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/

#ifndef __QUOS_CONNECT_H__
#define __QUOS_CONNECT_H__
#include "qhal_types.h"
#include "qhal_sdk_config.h"
#include "qhal_socket.h"
#include "qhal_system.h"
#include "qhal_errorCode.h"
#include "quos_tools.h"
#include "quos_socket.h"
#ifdef __cplusplus
extern "C"
{
#endif

#ifndef CONFIG_KERNEL_ENABLE_TLS
#define CONFIG_KERNEL_ENABLE_TLS 1 /* 平台是否支持TLS */
#endif

#ifndef CONFIG_KERNEL_MBEDTLS_LOGLEVEL
#define CONFIG_KERNEL_MBEDTLS_LOGLEVEL 0 /* 平台是否支持mbedtls日志 */
#endif

#ifndef CONFIG_PATCH_KERNEL_MBEDTLS_CONNECT
#define CONFIG_PATCH_KERNEL_MBEDTLS_CONNECT 0 /* 是否需要对mbedtlsconnect打补丁 */
#endif

#ifndef CONFIG_PATCH_KERNEL_MBEDTLS_PARSE_PK
#define CONFIG_PATCH_KERNEL_MBEDTLS_PARSE_PK 0 /* 是否需要对mbedtls_pk_parse_key打补丁 */
#endif

    typedef struct
    {
        enum
        {
            QUOS_CONNECT_SSLKEY_TYPE_NONE,
            QUOS_CONNECT_SSLKEY_TYPE_PSK,
            QUOS_CONNECT_SSLKEY_TYPE_X509,
        } type;
        union
        {
            struct
            {
                char *key;
                char *id;
            } psk;
            struct
            {
                char *cacert;
                char *clicert;
                char *clientKey;
            } x509;
        } val;
    } Quos_connectSslKey_t;

    typedef struct
    {
        char ip[QUOS_IP_ADDR_MAX_LEN + 1];
        quint16_t port;
    } Quos_connectAddr_t;

    /**
     * @brief Creates a deep copy of a Quos_connectSslKey_t structure.
     *
     * This function allocates memory for a new Quos_connectSslKey_t structure and copies the contents
     * from the provided sslKey. For PSK and X509 types, it duplicates the internal string members.
     * If any memory allocation fails during the copy process, all allocated memory is freed and NULL is returned.
     *
     * @param sslKey Pointer to the source Quos_connectSslKey_t structure to copy.
     * @return Pointer to the newly allocated and copied Quos_connectSslKey_t structure, or NULL on failure.
     */
    Quos_connectSslKey_t *Quos_connectSslKeyCopy(const Quos_connectSslKey_t *sslKey);

    /**
     * @brief Frees the memory allocated for a Quos_connectSslKey_t structure.
     *
     * This function releases all resources associated with the given SSL key.
     *
     * @param sslKey Pointer to the Quos_connectSslKey_t structure to be freed.
     */
    void Quos_connectSslKeyFree(Quos_connectSslKey_t *sslKey);

	/**
	 * @brief : init connection
	 * @param : none
	 * @return : OPRT_OK on success. Others on error, please refer to quos_errorCode.h
	 * @note : none
	 */
    oprt_ret Quos_connectInit(void);

    /**
     * @brief Closes the connection associated with the given socket file descriptor.
     *
     * This function terminates the connection and releases any resources associated
     * with the specified socket.
     *
     * @param sockFd The socket file descriptor to be closed.
     */
    void Quos_connectClose(pointer_t sockFd);

    /**
     * @brief Initializes a TCP server connection.
     *
     * This function sets up a TCP server using the specified connection ID and local port.
     *
     * @param cid      Connection identifier.
     * @param localPort Local TCP port to bind.
     * @return         A pointer_t handle to the initialized TCP server connection.
     */
    pointer_t Quos_connectTcpServerInit(quint16_t localPort, quint8_t maxClient);

    /**
     * @brief Accepts a TCP connection and sets it to non-blocking mode.
     *
     * This function uses the TCP server file descriptor to accept a new connection,
     * sets the new connection to non-blocking mode, and adds it to the list of readable sockets
     * if the kernel is configured to do so.
     *
     * @param tcpServerFd TCP server file descriptor.
     * @param addr Pointer to the address structure where the client's address information is stored.
     * @return pointer_t Returns the file descriptor of the newly accepted TCP connection,
     *                  or an error code if an error occurs.
     */
    pointer_t Quos_connectTcpAccept(pointer_t tcpServerFd, Quos_connectAddr_t *addr);

    /**
     * @brief Initializes a UDP connection.
     *
     * This function sets up a UDP connection using the specified connection ID, local port,
     * remote IP address, and remote port.
     *
     * @param cid        Connection identifier.
     * @param localPort  Local UDP port to bind.
     * @param remoteIp   Remote IP address as a null-terminated string.
     * @param remotePort Remote UDP port to connect to.
     * @return           A pointer_t handle to the initialized UDP connection, or NULL on failure.
     */
    pointer_t Quos_connectUdpInit(quint8_t cid, quint16_t localPort, const char *remoteIp, quint16_t remotePort);

    /**
     * @brief Initializes a TCP client connection.
     *
     * This function sets up a TCP client using the specified connection ID, remote IP address, and remote port.
     *
     * @param cid        Connection identifier.
     * @param remoteIp   Pointer to a string containing the remote IP address.
     * @param remotePort Remote port number to connect to.
     * @return           A pointer_t handle to the initialized TCP client connection.
     */
    pointer_t Quos_connectTcpClientInit(quint8_t cid, const char *remoteIp, quint16_t remotePort);

    /**
     * @brief Receive data from a UDP socket.
     *
     * This function receives data from a UDP socket and stores it in the provided buffer.
     *
     * @param sockFd    The socket file descriptor.
     * @param buf       Pointer to the buffer where the received data will be stored.
     * @param bufLen    The maximum length of the buffer in bytes.
     * @param recvLen   Pointer to a variable that will store the actual length of the received data.
     * @param peer      Pointer to a structure that will store the source address of the received data.
     * @return          Returns an oprt_ret status code indicating success or failure of the operation.

     */
    oprt_ret Quos_connectUdpSend(pointer_t sockFd, const void *peer, const void *buf, quint16_t bufLen, qbool *isSending, const void *param);

    /**
     * @brief Receive data from a TCP socket.
     *
     * This function receives data from a UDP socket and stores it in the provided buffer.
     *
     * @param sockFd    The socket file descriptor.
     * @param buf       Pointer to the buffer where the received data will be stored.
     * @param bufLen    The maximum length of the buffer in bytes.
     * @param recvLen   Pointer to a variable that will store the actual length of the received data.
     * @param peer      Pointer to a structure that will store the source address of the received data.
     * @return          Returns an oprt_ret status code indicating success or failure of the operation.

     */
    oprt_ret Quos_connectTcpSend(pointer_t sockFd, const void *peer, const void *buf, quint16_t bufLen, qbool *isSending, const void *param);


    /**
     * @brief Receives data from a TCP socket.
     *
     * This function reads data from the specified TCP socket into the provided buffer.
     *
     * @param sockFd   The socket file descriptor to receive data from.
     * @param buf      Pointer to the buffer where the received data will be stored.
     * @param bufLen   The maximum number of bytes to receive.
     * @return         Returns an oprt_ret status code indicating success or failure.
     */
    oprt_ret Quos_connectTcpRecv(pointer_t sockFd, void *buf, quint16_t bufLen);

    /**
     * @brief Receives data from a UDP socket.
     *
     * This function receives data from the specified UDP socket and stores it in the provided buffer.
     * It also retrieves the address information of the sender.
     *
     * @param sockFd    The socket file descriptor to receive data from.
     * @param buf       Pointer to the buffer where the received data will be stored.
     * @param bufLen    The length of the buffer in bytes.
     * @param addrInfo  Pointer to a Quos_connectAddr_t structure to store the sender's address information.
     *
     * @return oprt_ret Returns an operation result code indicating success or failure.
     */
    oprt_ret Quos_connectUdpRecv(pointer_t sockFd, void *buf, quint16_t bufLen, Quos_connectAddr_t *addrInfo);

    /**
     * @brief Closes an SSL connection associated with the given socket file descriptor.
     *
     * This function terminates the SSL/TLS session and releases any resources
     * associated with the specified socket.
     *
     * @param sockFd The socket file descriptor (pointer_t) representing the SSL connection to close.
     */
    void Quos_connectSslClose(pointer_t sockFd);

    /**
     * @brief Initializes a UDP SSL connection.
     *
     * This function sets up a UDP connection with SSL encryption using the specified connection ID,
     * hostname, remote IP address, remote port, and SSL key information.
     *
     * @param cid         Connection identifier.
     * @param hostname    The hostname to connect to.
     * @param remoteIp    The remote IP address as a string.
     * @param remotePort  The remote port number.
     * @param sslKey      Pointer to the SSL key structure containing SSL credentials.
     *
     * @return A pointer_t handle to the initialized connection, or NULL on failure.
     */
    pointer_t Quos_connectUdpSslInit(quint8_t cid, const char *hostname, const char *remoteIp, quint16_t remotePort, Quos_connectSslKey_t *sslKey);

    /**
     * @brief Initializes a TCP SSL client connection.
     *
     * This function sets up a TCP client connection with SSL/TLS encryption to a remote host.
     *
     * @param cid         Connection identifier.
     * @param hostname    The hostname of the remote server (can be NULL if not used).
     * @param remoteIp    The IP address of the remote server as a string.
     * @param remotePort  The port number of the remote server.
     * @param sslKey      Pointer to the SSL key structure containing certificates and keys.
     *
     * @return            A pointer_t handle to the initialized connection, or NULL on failure.
     */
    pointer_t Quos_connectTcpSslClientInit(quint8_t cid, const char *hostname, const char *remoteIp, quint16_t remotePort, Quos_connectSslKey_t *sslKey);

    /**
     * @brief Sends data over an SSL connection.
     *
     * This function sends a buffer of data to a peer over a secure SSL connection using the specified socket file descriptor.
     *
     * @param sockFd   The socket file descriptor for the SSL connection.
     * @param peer     Pointer to the peer information or address structure.
     * @param buf      Pointer to the buffer containing the data to be sent.
     * @param bufLen   Length of the data buffer to send.
     * @return         Operation result code (oprt_ret).
     */
    oprt_ret Quos_connectSslSend(pointer_t sockFd, const void *peer, const void *buf, quint16_t bufLen, qbool *isSending, const void *param);

    /**
     * @brief Receive data from an SSL connection.
     * @param sockFd    The SSL socket file descriptor.
     * @param buf       Buffer to store received data.
     * @param bufLen    Length of the buffer.
     * @return          Returns 0 on success, or an error code on failure.
     */
    oprt_ret Quos_connectSslRecv(pointer_t sockFd, void *buf, quint16_t bufLen);
	
	/**
    ** @brief : clean connection
    ** @param [in] type: socket type
    ** @return : none
    ** @note : none
    **/
    void Quos_connectClean(quint8_t type);


#ifdef __cplusplus
}
#endif

#endif /* __QUOS_CONNECT_H__ */
