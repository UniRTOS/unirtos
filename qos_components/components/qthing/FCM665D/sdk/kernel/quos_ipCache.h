/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : Cache valid IP addresses to reduce dns frequency.
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/
#ifndef __QUOS_IP_CACHE_H__
#define __QUOS_IP_CACHE_H__

#include "qhal_types.h"
#include "qhal_sdk_config.h"
#include "qhal_socket.h"

#ifdef __cplusplus
extern "C"
{
#endif

	/**
	 * @brief : Set the default ip address of the domain name
	 * @param [in] domain: domain name
	 * @param [in] ip: Default ip address
	 * @return : none
	 * @note : if ip is NULL, clear the default ip address corresponding to domain
	 */
	void Quos_ipCacheSetDefaultIp(const char *domain, const char *ip);

	/**
	 * @brief : Obtain an ip address based on the domain name
	 * @param [in] cid: context id
	 * @param [in] domain: domain name
	 * @param [out] ip: ip address
	 * @return : TRUE on success. Others on error
	 * @note : created if the domain name does not exist
	 */
	char *Quos_ipCacheGetIp(quint8_t cid, const char *domain);

	/**
	 * @brief : The valid ip number corresponding to the current domain name is notified after the application layer connection is successful
	 * @param [in] chlFd: channel handle
	 * @return : none
	 * @note : this function is invoked after receiving the service connection response.
	 */
	void Quos_ipCacheSetValidIp(void *chlFd);

	/**
	 * @brief : Obtain a valid ip address based on the domain name
	 * @param [in] domain: domain name
	 * @param [out] ip: ip address
	 * @return : TRUE on success. Others on error
	 * @note : none
	 */
	oprt_ret Quos_ipCacheGetValidIp(const char *domain, char *ip);

	/**
	 * @brief : socket channel handle is bound to the domain name
	 * @param [in] chlFd: channel handle
	 * @param [in] domain: domain name
	 * @return : none
	 * @note : none
	 */
	void Quos_ipCacheWaittingConnect(void *chlFd, const char *domain);

	/**
	 * @brief : Delete a specified domain node
	 * @param [in] domain: domain name
	 * @return : none
	 * @note : none
	 */
	void Quos_ipCacheDelete(const char *domain);

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_IP_CACHE_H__ */
