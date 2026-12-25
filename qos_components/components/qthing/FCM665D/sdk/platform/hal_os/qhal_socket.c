#include "qhal_errorCode.h"
#include "qhal_socket.h"
#include "qhal_os_define.h"

#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <stddef.h>
#include <errno.h>
#include "lwip/api.h"
#include "lwip/sockets.h"
#include "lwip/netdb.h"
#include "lwip/ip4_addr.h"
#include <lwip/sockets.h>
#include "ql_wlan.h"
qint32_t Qhal_socket_getErrno(void)
{
    return errno;
}

Qhal_socket_t Qhal_socket_create(Qhal_socketProtocol_e type)
{
	qint32_t fd = -1;

    if (QHAL_PROTOCOL_TCP == type)
    {
        fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    }
    else if (QHAL_PROTOCOL_UDP == type)
    {
        fd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    }
    else if (QHAL_PROTOCOL_RAW == type)
    {
        fd = socket(AF_INET, SOCK_RAW, IPPROTO_RAW);
    }
    else
    {
        return OPRT_INVALID_PARM;
    }

    if (fd < 0)
    {
        return OPRT_SOCK_CREATE_FAILED;
    }
	return fd;
}

oprt_ret Qhal_socket_setsockopt_reuseaddr(Qhal_socket_t fd, qint32_t optval)
{
    int size = (int)optval;
    if (0 != setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &size, sizeof(size)))
    {
        return -errno;
    }
    return OPRT_OK;
}

oprt_ret Qhal_socket_setsockopt_sndtimeo(Qhal_socket_t fd, quint32_t optval)
{
    struct timeval timeout;
    timeout.tv_sec = optval / 1000;
    timeout.tv_usec = optval % 1000;
    if (0 != setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout)))
    {
        return OPRT_SOCK_SETOPTION_FAILED;
    }
    return OPRT_OK;
}

oprt_ret Qhal_socket_setsockopt_rcvtimeo(Qhal_socket_t fd, quint32_t optval)
{
    struct timeval timeout;
    timeout.tv_sec = optval / 1000;
    timeout.tv_usec = optval % 1000;
    if (0 != setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)))
    {
        return -errno;
    }
    return OPRT_OK;
}

oprt_ret Qhal_socket_setsockopt_tcp_nodelay(Qhal_socket_t fd, qint32_t optval)
{
    int flag = (int)optval;
    if (0 != setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &flag, sizeof(flag)))
    {
        return -errno;
    }
    return OPRT_OK;
}
oprt_ret Qhal_socket_bind(Qhal_socket_t fd, const char *addr, const quint16_t port)
{
	struct sockaddr_in addr_in;
    bzero(&addr_in, sizeof(addr));
    addr_in.sin_family = AF_INET;
    addr_in.sin_port = htons(port);
    if (addr)
    {
        addr_in.sin_addr.s_addr = inet_addr(addr);
    }
    else
    {
        // Qhal_wifi_ip_t ipInfo = {0};
        // Qhal_wifi_getIp(QHAL_WIFI_IF_STATION, &ipInfo);
        // addr_in.sin_addr.s_addr = inet_addr((const char *)(ipInfo.ip));
        addr_in.sin_addr.s_addr = htonl(INADDR_ANY);
    }
    qint32_t ret = bind(fd, (struct sockaddr *)&addr_in, sizeof(addr_in));

    if (ret < 0)
    {
        return OPRT_COM_ERROR;
    }

    return OPRT_OK;
}

oprt_ret Qhal_socket_listen(Qhal_socket_t fd, const qint32_t backlog)
{
	qint32_t ret = listen(fd, backlog);

    if (ret < 0)
    {
        return OPRT_COM_ERROR;
    }

    return OPRT_OK;
}

oprt_ret Qhal_socket_connect(Qhal_socket_t fd, const char *addr, const quint16_t port)
{
	struct sockaddr_in addr_in;
    bzero(&addr_in, sizeof(addr));
    addr_in.sin_family = AF_INET;
    addr_in.sin_port = htons(port);
    if (addr)
    {
        addr_in.sin_addr.s_addr = inet_addr(addr);
    }
    else
    {
        addr_in.sin_addr.s_addr = htonl(INADDR_ANY);
    }
    qint32_t ret = connect(fd, (struct sockaddr *)&addr_in, sizeof(addr_in));

    if (ret < 0)
    {
        return OPRT_SOCK_CONN_FAILED;
    }

    return OPRT_OK;
}

oprt_ret Qhal_socket_accept(Qhal_socket_t fd, char *addr, quint16_t *port)
{
    struct sockaddr_in sock_addr;
    socklen_t len = sizeof(struct sockaddr_in);
    qint32_t ret = accept(fd, (struct sockaddr *)&sock_addr, &len);

    if (ret < 0)
    {
        return OPRT_COM_ERROR;
    }

    if (addr)
    {
        char *addr_str = inet_ntoa(sock_addr.sin_addr);
        strcpy(addr, addr_str);
    }

    if (port)
    {
        *port = ntohs((sock_addr.sin_port));
    }

    return ret;
}

oprt_ret Qhal_socket_setBlock(Qhal_socket_t fd, const qbool block)
{
#if ( defined(_WIN32) || defined(_WIN32_WCE) ) && !defined(EFIX64) && \
    !defined(EFI32)
    if (block)
    {
        quint32_t ul = 0;
        ioctl(fd, FIONBIO, &ul);
    }
    else
    {
        quint32_t ul = 1;
        ioctl(fd, FIONBIO, &ul);
    }
#else
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags < 0) 
    {
        return OPRT_COM_ERROR;
    }
    if (block)
    {
        flags &= ~O_NONBLOCK;
    }
    else
    {
        flags |= O_NONBLOCK;
    }
    if (fcntl(fd, F_SETFL, flags) < 0) 
    {
        return OPRT_COM_ERROR;
    }
#endif
    return OPRT_OK;
}



qint32_t Qhal_socket_send(Qhal_socket_t fd, const void *buf, const quint32_t nbytes)
{
    return send(fd, buf, nbytes, MSG_MORE);
}

qint32_t Qhal_socket_send_to(Qhal_socket_t fd, const void *buf, const quint32_t nbytes, const char *addr, const quint16_t port)
{
    struct sockaddr_in addr_in;
    bzero(&addr_in, sizeof(addr));
    addr_in.sin_family = AF_INET;
    addr_in.sin_port = htons(port);
    if (addr)
    {
        addr_in.sin_addr.s_addr = inet_addr(addr);
    }
    else
    {
        addr_in.sin_addr.s_addr = htonl(INADDR_ANY);
    }
    return sendto(fd, buf, nbytes, 0, (struct sockaddr *)&addr_in, sizeof(addr_in));
}

qint32_t Qhal_socket_recv(Qhal_socket_t fd, void *buf, const quint32_t nbytes)
{
    return recv(fd, buf, nbytes, 0);
}

qint32_t Qhal_socket_recvfrom(Qhal_socket_t fd, void *buf, const quint32_t nbytes, char *addr, quint16_t *port)
{
 	struct sockaddr_in sock_addr;
    socklen_t len = sizeof(struct sockaddr_in);
    qint32_t ret = recvfrom(fd, buf, nbytes, 0, (struct sockaddr *)&sock_addr, &len);

    if (ret < 0)
    {
        return OPRT_COM_ERROR;
    }

    if (addr)
    {
        char *addr_str = inet_ntoa(sock_addr.sin_addr);
        strcpy(addr, addr_str);
    }

    if (port)
    {
        *port = ntohs((sock_addr.sin_port));
    }

    return ret;
}

oprt_ret Qhal_socket_close(Qhal_socket_t fd)
{
    // if(Qhal_socket_shutdown(fd, SHUT_WR)< 0 || close(fd) < 0)
    qint32_t ret = close(fd);

    if (ret < 0)
    {
        return OPRT_COM_ERROR;
    }

    return OPRT_OK;
}

oprt_ret Qhal_socket_shutdown(Qhal_socket_t fd, const qint32_t how)
{
    qint32_t ret = shutdown(fd, how);

    if (ret < 0)
    {
        return OPRT_COM_ERROR;
    }

    return OPRT_OK;
}

oprt_ret Qhal_socket_ipAddAllowList(char *ip)
{
	return OPRT_NOT_SUPPORTED;
} 

oprt_ret Qhal_socket_gethostbyname(quint8_t cid, const char *domain, char *ip[], quint32_t ipNumMax)
{
    struct hostent *host = NULL;
    if (NULL == (host = gethostbyname(domain)))
    {
        return OPRT_COM_ERROR;
    }

    quint32_t i;
    for (i = 0; NULL != host->h_addr_list[i] && i < ipNumMax; i++)
    {
        strcpy(ip[i], inet_ntoa(*(struct in_addr *)host->h_addr_list[i]));
    }

    return i;
}


oprt_ret Qhal_socket_fd_set(Qhal_socket_t fd, Qhal_fdSet_t *fds)
{
    FD_SET(fd, fds);
    return OPRT_OK;
}

oprt_ret Qhal_socket_fd_clear(Qhal_socket_t fd, Qhal_fdSet_t *fds)
{
    FD_CLR(fd, fds);
    return OPRT_OK;
}

oprt_ret Qhal_socket_fd_isset(Qhal_socket_t fd, Qhal_fdSet_t *fds)
{
    return FD_ISSET(fd, fds);
}

oprt_ret Qhal_socket_fd_zero(Qhal_fdSet_t *fds)
{
    FD_ZERO((fd_set *)fds);
    return OPRT_OK;
}

qint32_t Qhal_socket_select(Qhal_socket_t maxfd, Qhal_fdSet_t *readfds, Qhal_fdSet_t *writefds, Qhal_fdSet_t *errorfds, quint32_t ms_timeout)
{
    struct timeval *tmp = NULL;
    struct timeval timeout = {ms_timeout / 1000, (ms_timeout % 1000) * 1000};
    if (0 != ms_timeout)
    {
        tmp = &timeout;
    }
    else
    {
        tmp = NULL;
    }

    return select(maxfd, (fd_set *)readfds, (fd_set *)writefds, (fd_set *)errorfds, tmp);
}

oprt_ret Qhal_socket_getLocalIp(quint8_t cid, char *ipAddr, quint32_t ipAddrLen)
{
    ql_ip_status_s wNetConfig = {0};

    if (NULL == ipAddr)
    {
        return OPRT_INVALID_PARM;
    }
    int ret = ql_wlan_get_ip_status(&wNetConfig, QL_STATION);
    if (0 != ret)
    {
        Qhal_log_output("ql_wlan_get_ip_status fail,ret:%d\r\n", ret);
        return OPRT_COM_ERROR;
    }
    strncpy((char *)ipAddr,wNetConfig.ip, ipAddrLen);
    return OPRT_OK;
}