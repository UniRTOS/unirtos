/**
 * @file ql_flash.h
 * @author ZhangYuanyuan (yuan.zhang@quectel.com)
 * @brief 此操作为片内FLASH操作，请勿随意操作
 * @version 0.1
 * @date 2024-05-09
 * 
 * Copyright (c) 2024, Quectel Wireless Solutions Co., Ltd. All rights reserved. Quectel Wireless Solutions Proprietary and Confidential.
 * 
 */

#ifndef QL_FLASH_H
#define QL_FLASH_H

#include "ql_type.h"

#ifdef __cplusplus
extern "C"
{
#endif

/// @brief FLASH操作的错误码
typedef enum {
    QL_EF_NO_ERR                = 0,
    QL_EF_ERASE_ERR             = -1,
    QL_EF_READ_ERR              = -2,
    QL_EF_WRITE_ERR             = -3,
    QL_EF_ENV_NAME_ERR          = -4,
    QL_EF_ENV_NAME_EXIST        = -5,
    QL_EF_ENV_FULL              = -6,
    QL_EF_ENV_INIT_FAILED       = -7,
    QL_EF_READ_ADDR_OVERFLOW    = -9,
} ql_errcode_flash_t;

/**
 * @brief 给内部flash上锁
 * 
 * @param key 密钥
 * @return ql_ret_t 操作结果，QL_RET_OK表示成功，其他值表示失败
 * 
 * @details 给内部flash上锁，上锁之后调用ql_flash_xxxx相关接口将无法执行写和擦操作，读不受影响
 * 
 * @note 是否硬件层面上锁，这个和具体平台有关，如果平台支持硬件层面的上锁，则进行硬件层面的上锁，如果不支持则软件层面的拦截
 */
ql_ret_t ql_flash_lock(uint32_t key);

/**
 * @brief 解锁内部flash
 * 
 * @param key 密钥
 * @return ql_ret_t 操作结果，QL_RET_OK表示成功，其他值表示失败
 * 
 * @details 解锁内部flash，使得可以进行写和擦操作
 */
ql_ret_t ql_flash_unlock(uint32_t key);

/**
 * @brief 从flash中读取数据
 * 
 * @param offset 相对于 FLASH base 的偏移
 * @param buff 存放读取数据的缓冲区
 * @param size 需要读取的字节数
 * @return ql_ret_t 操作结果，QL_RET_OK表示成功，其他值表示失败
 * 
 * @details 从指定的flash偏移位置读取数据到缓冲区中
 */
ql_ret_t ql_flash_read(uint32_t offset, uint8_t *buff, uint32_t size);

/**
 * @brief 向flash中写入数据
 * 
 * @param offset 相对于 FLASH base 的偏移
 * @param data 需要写入的数据存放地址
 * @param size 需要写入数据的字节数
 * @return ql_ret_t 操作结果，QL_RET_OK表示成功，其他值表示失败
 * 
 * @note 需要注意页处理和扇区处理,另外在写入之前请先进行擦除操作
 * 
 * @details 向指定的flash偏移位置写入数据
 */
ql_ret_t ql_flash_write(uint32_t offset, uint8_t *data, uint32_t size);

/**
 * @brief 验证闪存擦除操作是否成功
 * 
 * @param offset 要验证的闪存区域的起始偏移量
 * @param size 要验证的闪存区域的大小
 * @return ql_ret_t 操作结果，QL_RET_OK表示成功，其他值表示失败
 * 
 * @details 该函数用于验证从指定偏移量开始的闪存区域擦除操作是否成功
 */
ql_ret_t ql_flash_verify_erase(uint32_t offset, uint32_t size);

/**
 * @brief 擦除flash中的数据
 * 
 * @param offset 相对于 FLASH base 的偏移
 * @param size 需要擦除数据的字节数
 * @return ql_ret_t 操作结果，QL_RET_OK表示成功，其他值表示失败
 * 
 * @note 此函数仅支持4K对齐的擦除，如果offset不在4KB对齐的位置，会先读取offset所在的4K数据到RAM中，再擦除offset所在的4K的FLASH，
 * 然后再擦除ram中[offset, offset + len)的数据，最后再写入ram中数据到offset所在4K到FLASH扇区中.具体实现在不同的模组可能略有差异
 * 
 * @details 擦除指定的flash偏移位置的数据
 */
ql_ret_t ql_flash_erase(uint32_t offset, uint32_t size);

/**
 * @brief 
 * 
 * @param key 
 * @param value_buf 
 * @param buf_len 
 * @param *value_len 
 * @return int32_t read len 
 */
int32_t ql_flash_nv_parttion_read(char *key, void *value_buf, uint32_t buf_len, int32_t *value_len);

/**
 * @brief
 *
 * @param key
 * @param value_buf
 * @param buf_len
 * @return ql_ret_t
 */
ql_ret_t ql_flash_nv_parttion_write(char *key, void *value_buf, uint32_t buf_len);

/**
 * @brief
 *
 * @param key
 * @return ql_ret_t
 */
ql_ret_t ql_flash_nv_parttion_del(char* key);

#ifdef __cplusplus
} /*"C" */
#endif

#endif /* __QL_FLASH_H__ */
