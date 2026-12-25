/**
 * @file ql_error.h
 * @author ZhangYuanyuan (yuan.zhang@quectel.com)
 * @brief 
 * @version 0.1
 * @date 2024-04-26
 * 
 * Copyright (c) 2024, Quectel Wireless Solutions Co., Ltd. All rights reserved. Quectel Wireless Solutions Proprietary and Confidential.
 * 
 */
#ifndef  __QL_ERROR_H_
#define  __QL_ERROR_H_


typedef enum
{
	QL_NO_ERROR 			= 0,
	QL_SUCCESS 				= 0,
	QL_INVALID_PARAM_ERR 	= -2,
	QL_READ_NVM_ERR			= -3,
	QL_STORAGE_NVM_ERR		= -4,
	QL_MALLOC_MEMORY_ERR 	= -5,
	QL_TIMEOUT_ERR			= -6,
	
	QL_GENERAL_ERROR  		= 0xFFFFFFFFUL,
} ql_errcode_e;

#endif//QL_ERROR_H
