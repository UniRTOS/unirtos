/**
 * @file qhal_socket.h
 * @brief The implementation of OS socket operations
 * @version 0.0.1
 * @date 2023.03.02
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_SOCKET_H__
#define __QHAL_SOCKET_H__

#include "qhal_types.h"
#include "qhal_os_define.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Socket protocol types
     */
    typedef enum
    {
        QHAL_PROTOCOL_TCP = 0, /**< TCP protocol type (connection-oriented, reliable) */
        QHAL_PROTOCOL_UDP = 1, /**< UDP protocol type (connectionless, unreliable) */
        QHAL_PROTOCOL_RAW = 2  /**< RAW protocol type (direct access to lower-level protocols) */
    } Qhal_socketProtocol_e;

    /**
     * @brief Create a TCP/UDP socket
     * @param[in] type Protocol type, TCP or UDP
     * @return Socket file descriptor on success, negative value on failure
     * @note This API is used for creating a TCP/UDP socket.
     *       The returned file descriptor can be used with other socket functions.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    Qhal_socket_t Qhal_socket_create(Qhal_socketProtocol_e type);

    /**
     * @brief Set socket option SO_REUSEADDR
     * @param[in] fd Socket file descriptor
     * @param[in] optval Value of the option (typically 1 to enable, 0 to disable)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for setting the SO_REUSEADDR socket option.
     *       When enabled, it allows reuse of local addresses, useful for quick restarts of servers.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_setsockopt_reuseaddr(Qhal_socket_t fd, qint32_t optval);

    /**
     * @brief Set socket option SO_SNDTIMEO
     * @param[in] fd Socket file descriptor
     * @param[in] optval Send timeout value in milliseconds
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for setting the SO_SNDTIMEO socket option.
     *       This sets the timeout for send operations on the socket.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_setsockopt_sndtimeo(Qhal_socket_t fd, quint32_t optval);

    /**
     * @brief Set socket option SO_RCVTIMEO
     * @param[in] fd Socket file descriptor
     * @param[in] optval Receive timeout value in milliseconds
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for setting the SO_RCVTIMEO socket option.
     *       This sets the timeout for receive operations on the socket.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
    */
    oprt_ret Qhal_socket_setsockopt_rcvtimeo(Qhal_socket_t fd, quint32_t optval);

    /**
     * @brief Set socket option TCP_NODELAY
     * @param[in] fd Socket file descriptor
     * @param[in] optval Value of the option (typically 1 to enable, 0 to disable)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for setting the TCP_NODELAY socket option.
     *       When enabled, it disables the Nagle algorithm, reducing latency for small packets.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_setsockopt_tcp_nodelay(Qhal_socket_t fd, qint32_t optval);

    /**
     * @brief Get local IP address
     * @param[in] cid Connection ID
     * @param[out] ipAddr Buffer to store local IP address (at least 16 bytes)
     * @param[in] ipAddrLen Length of the IP address buffer
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for getting local IP address in dotted decimal notation (e.g., "192.168.1.1").
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_getLocalIp(quint8_t cid, char *ipAddr, quint32_t ipAddrLen);

    /**
     * @brief Bind to network
     * @param[in] fd Socket file descriptor
     * @param[in] addr Address information of the server (IP address string)
     * @param[in] port Port information of the server
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for binding a socket to a specific local address and port.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_bind(Qhal_socket_t fd, const char *addr, const quint16_t port);

    /**
     * @brief Listen on a socket
     * @param[in] fd Socket file descriptor
     * @param[in] backlog Maximum number of pending connections in the queue
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for listening to incoming connections on a bound socket.
     *       Only applicable to TCP sockets.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_listen(Qhal_socket_t fd, const qint32_t backlog);

    /**
     * @brief Accept an incoming connection
     * @param[in] fd Listening socket file descriptor
     * @param[out] addr Buffer to store client IP address (can be NULL if not needed)
     * @param[out] port Pointer to store client port number (can be NULL if not needed)
     * @return New socket file descriptor on success, negative value on error
     * @note This API is used for accepting a connection on a listening socket.
     *       Only applicable to TCP sockets. Blocks until a connection is received.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_accept(Qhal_socket_t fd, char *addr, quint16_t *port);

    /**
     * @brief Connect to a network
     * @param[in] fd Socket file descriptor
     * @param[in] addr Address information of the server (IP address string)
     * @param[in] port Port information of the server
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for connecting to a remote server.
     *       For TCP sockets, this establishes a connection.
     *       For UDP sockets, this sets the default destination.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_connect(Qhal_socket_t fd, const char *addr, const quint16_t port);

    /**
     * @brief Sets the blocking mode of a socket file descriptor.
     *
     * This function configures the specified socket file descriptor to operate in either
     * blocking or non-blocking mode, depending on the value of the 'block' parameter.
     *
     * @param[in] fd The socket file descriptor to configure
     * @param[in] block If true, sets the socket to blocking mode; if false, sets to non-blocking mode
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note In blocking mode, socket operations wait until completion.
     *       In non-blocking mode, socket operations return immediately, possibly with partial results.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_setBlock(Qhal_socket_t fd, const qbool block);

    /**
     * @brief Receive data from a specified server
     * @param[in] fd Socket file descriptor
     * @param[out] buf Buffer to store received data
     * @param[in] nbytes Maximum number of bytes to receive
     * @param[out] addr Buffer to store sender IP address (at least 16 bytes)
     * @param[out] port Pointer to store sender port number
     * @return Number of bytes received on success, negative value on error
     * @note This API is used for receiving data from a specified server (connectionless receive).
     *       Typically used with UDP sockets to receive data from any sender.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_recvfrom(Qhal_socket_t fd, void *buf, const quint32_t nbytes, char *addr, quint16_t *port);

    /**
     * @brief Receive data from network
     * @param[in] fd Socket file descriptor
     * @param[out] buf Buffer to store received data
     * @param[in] nbytes Maximum number of bytes to receive
     * @return Number of bytes received on success, negative value on error
     * @note This API is used for receiving data from network (connection-oriented receive).
     *       Typically used with TCP sockets to receive data from the connected peer.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_recv(Qhal_socket_t fd, void *buf, const quint32_t nbytes);

    /**
     * @brief Send data to a specified server
     * @param[in] fd Socket file descriptor
     * @param[in] buf Buffer containing data to send
     * @param[in] nbytes Number of bytes to send
     * @param[in] addr Destination IP address string
     * @param[in] port Destination port number
     * @return Number of bytes sent on success, negative value on error
     * @note This API is used for sending data to a specified server (connectionless send).
     *       Typically used with UDP sockets to send data to a specific destination.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_send_to(Qhal_socket_t fd, const void *buf, const quint32_t nbytes, const char *addr, const quint16_t port);

    /**
     * @brief Send data to network
     * @param[in] fd Socket file descriptor
     * @param[in] buf Buffer containing data to send
     * @param[in] nbytes Number of bytes to send
     * @return Number of bytes sent on success, negative value on error
     * @note This API is used for sending data to network (connection-oriented send).
     *       Typically used with TCP sockets to send data to the connected peer.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_send(Qhal_socket_t fd, const void *buf, const quint32_t nbytes);

    /**
     * @brief Shutdown a socket connection
     * @param[in] fd Socket file descriptor
     * @param[in] how Shutdown type (0: receive, 1: send, 2: both)
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for shutting down a socket connection.
     *       Depending on the 'how' parameter, it can disable further receive, send, or both operations.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_shutdown(Qhal_socket_t fd, const qint32_t how);

    /**
     * @brief Close a socket file descriptor
     * @param[in] fd Socket file descriptor
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for closing a socket and releasing associated resources.
     *       After calling this function, the file descriptor should not be used.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_close(Qhal_socket_t fd);

    /**
     * @brief Get the last socket error code
     * @return Last socket error code (system-specific)
     * @note This API is used for getting the last socket error code.
     *       The returned value corresponds to the error codes of the underlying system.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_getErrno(void);

    /**
     * @brief Get address information by domain name
     * @param[in] cid Context ID for network connection
     * @param[in] domain Domain name to resolve
     * @param[out] ip Array of buffers to store resolved IP addresses (each at least 16 bytes)
     * @param[in] ipNumMax Maximum number of IP addresses to return
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for resolving domain names to IP addresses (DNS lookup).
     *       Multiple IP addresses may be returned for a single domain name.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_gethostbyname(quint8_t cid, const char *domain, char *ip[], quint32_t ipNumMax);

    /**
     * @brief Add a file descriptor to the set
     * @param[in] fd Socket file descriptor to add
     * @param[in,out] fds Pointer to file descriptor set
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for adding a file descriptor to the set for use with select().
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_fd_set(Qhal_socket_t fd, Qhal_fdSet_t *fds);

    /**
     * @brief Clear a file descriptor from the set
     * @param[in] fd Socket file descriptor to clear
     * @param[in,out] fds Pointer to file descriptor set
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for clearing a file descriptor from the set for use with select().
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_fd_clear(Qhal_socket_t fd, Qhal_fdSet_t *fds);

    /**
     * @brief Check if a file descriptor is in the set
     * @param[in] fd Socket file descriptor to check
     * @param[in] fds Pointer to file descriptor set
     * @return Non-zero if the file descriptor is in the set, zero otherwise
     * @note This API is used for checking if a file descriptor is in the set for use with select().
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_fd_isset(Qhal_socket_t fd, Qhal_fdSet_t *fds);

    /**
     * @brief Clear all file descriptors in the set
     * @param[in,out] fds Pointer to file descriptor set
     * @return OPRT_OK on success, otherwise an error code (refer to qhal_errorCode.h)
     * @note This API is used for clearing all file descriptors in the set for use with select().
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_socket_fd_zero(Qhal_fdSet_t *fds);

    /**
     * @brief Get available file descriptors
     * @param[in] maxfd Maximum file descriptor number plus one
     * @param[in,out] readfds Set of file descriptors to check for readability (can be NULL)
     * @param[in,out] writefds Set of file descriptors to check for writability (can be NULL)
     * @param[in,out] errorfds Set of file descriptors to check for errors (can be NULL)
     * @param[in] ms_timeout Timeout in milliseconds (0 for immediate return, -1 for infinite wait)
     * @return Number of file descriptors that are ready, negative value on error
     * @note This API is used for checking the status of multiple file descriptors simultaneously.
     *       It blocks until at least one file descriptor is ready or the timeout expires.
     * @note LTE_AT(required) LTE_Open(required) WIFI_HEX(required) WIFI_Open(required) BLE_HEX(optional) BLE_Open(optional)
     */
    qint32_t Qhal_socket_select(Qhal_socket_t maxfd, Qhal_fdSet_t *readfds, Qhal_fdSet_t *writefds, Qhal_fdSet_t *errorfds, quint32_t ms_timeout);

#ifdef __cplusplus
}
#endif

#endif /*__QHAL_SOCKET_H__ */