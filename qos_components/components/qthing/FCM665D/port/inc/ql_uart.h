/**
 * @file ql_uart.h
 * @author ZhangYuanyuan (yuan.zhang@quectel.com)
 * @brief
 * @version 0.1
 * @date 2024-04-24
 *
 * Copyright (c) 2024, Quectel Wireless Solutions Co., Ltd. All rights reserved. Quectel Wireless Solutions Proprietary and Confidential.
 *
 */
#ifndef QL_UART_H
#define QL_UART_H

#include "ql_type.h"
#include <driver/hal/hal_uart_types.h>

#ifdef __cplusplus
extern "C" {
#endif

/// @brief 串口接收中断回调函数，此函数串口的在中断中运行，建议尽量的快，不要有阻塞
typedef void (*ql_uart_cb)(int16_t port, void *param);

typedef enum {
    QL_UART_SUCCESS                 = 0,
    QL_UART_EXECUTE_ERR             = -1,
    QL_UART_INVALID_PARAM_ERR       = -2,
    QL_UART_NOT_SUPPORT             = -3,
    QL_UART_INVALID_ID              = -4,
    QL_UART_INVALID_SIZE            = -5,
    QL_UART_RX_TIMEOUT              = -6,
    QL_UART_BAUD_RATE_NOT_SUPPORT   = -7,
    QL_UART_ID_NOT_INIT             = -8,
} ql_uart_errcode_t;

/// @brief
typedef enum {
    QL_UART_PORT_0 = 0,
    QL_UART_PORT_1,
    QL_UART_PORT_2,
    QL_UART_PORT_MAX
} ql_uart_port_t;

/// @brief
typedef enum {
    QL_UART_FC_NONE = 0,
    QL_UART_FC_HW_RTS_CTS,
    QL_UART_FC_MAX
} ql_uart_flowctrl_t;

/// @brief 串口停止位枚举
typedef enum{
    QL_UART_STOPBIT_1 = 0,
    QL_UART_STOPBIT_2,
    QL_UART_STOPBIT_MAX
}ql_uart_stopbit_t;

/// @brief
typedef enum {
    QL_UART_DATABIT_5 = 0,
    QL_UART_DATABIT_6,
    QL_UART_DATABIT_7,
    QL_UART_DATABIT_8,
    QL_UART_DATABIT_MAX
} ql_uart_databit_t;

/// @brief
typedef enum {
    QL_UART_PARITY_NONE = 0,    /**< parity disable */
    QL_UART_PARITY_ODD = 1,     /**< odd parity enable */
    QL_UART_PARITY_EVEN = 2,    /**< even parity enable */
    QL_UART_PARITY_MAX
}ql_uart_parity_t;

/// @brief 数据TX模式枚举
typedef enum
{
    QL_UART_TX_MODE_POLL = 0,    /**< 阻塞模式 */
    QL_UART_TX_MODE_INT,         /**< 通过中断的异步模式 */
    QL_UART_TX_MODE_DMA,         /**< 通过DMA模式发送,异步发送 */
    QL_UART_TX_MODE_MAX
}ql_uart_tx_mode_t;

/// @brief 数据RX模式枚举
typedef enum
{
    QL_UART_RX_MODE_POLL = 0,    /**< 阻塞模式,获取数据 */
    QL_UART_RX_MODE_INT,         /**< 通过中断的异步模式 */
    QL_UART_RX_MODE_DMA,         /**< 通过DMA模式接收,异步接收 */
    QL_UART_RX_MODE_MAX
}ql_uart_rx_mode_t;

/// @brief 串口波特率枚举
typedef enum {
    QL_UART_BAUDRATE_1200 = 1200,
    QL_UART_BAUDRATE_2400 = 2400,
    QL_UART_BAUDRATE_4800 = 4800,
    QL_UART_BAUDRATE_9600 = 9600,
    QL_UART_BAUDRATE_19200 = 19200,
    QL_UART_BAUDRATE_38400 = 38400,
    QL_UART_BAUDRATE_115200 = 115200,
    QL_UART_BAUDRATE_230400 = 230400,
    QL_UART_BAUDRATE_460800 = 460800,
    QL_UART_BAUDRATE_921600 = 921600,
    QL_UART_BAUDRATE_2000000 = 2000000,
    QL_UART_BAUDRATE_3250000 = 3250000,
    QL_UART_BAUDRATE_6000000 = 6000000,
    QL_UART_BAUDRATE_MAX,
}ql_uart_baudrate_t;

/// @brief 串口配置信息结构体
typedef struct _ql_uart_config_t{    
    ql_uart_baudrate_t      baudrate;   /**< 波特率 */
    ql_uart_databit_t       data_bit;   /**< 数据位 */
    ql_uart_stopbit_t       stop_bit;   /**< 停止位 */
    ql_uart_parity_t        parity;     /**< 校验位 */
    ql_uart_flowctrl_t      flow_ctrl;  /**< 流控 */
    ql_uart_tx_mode_t       tx_mode;    /**< 发送模式 */
    ql_uart_rx_mode_t       rx_mode;    /**< 接收模式 */
}ql_uart_config_t;

typedef struct {
    uart_id_t uart_id;
} ql_uart_map_t;

/**
 * @brief 设置串口波特率
 * 
 * @param port 端口号
 * @param baudrate 波特率
 * @return ql_ret_t 错误码
 * 
 * @note 此接口设置串口波特率，此接口用于调整串口初始化之后的波特率调整
 * 
 */
ql_ret_t ql_uart_set_baudrate(ql_uart_port_t port, uint32_t baudrate);


/**
 * @brief 设置串口属性配置
 * 
 * @param port 端口号
 * @param cfg 配置信息
 * @return ql_ret_t 错误码
 */
ql_ret_t ql_uart_set_dcbconfig(ql_uart_port_t port, ql_uart_config_t *cfg);

/**
 * @brief 获取串口属性配置
 * 
 * @param port 端口号
 * @param cfg 配置信息
 * @return ql_ret_t 错误码
 */
ql_ret_t ql_uart_get_dcbconfig(ql_uart_port_t port, ql_uart_config_t *cfg);

/**
 * @brief 打开串口
 * 
 * @param port 端口号
 * @return ql_ret_t 错误码
 * 
 * @note 此接口不会使能TX或者RX的中断，具体参考 @see ql_uart_set_rx_cb 和 @see ql_uart_set_tx_cb
 */
ql_ret_t ql_uart_open(ql_uart_port_t port);

/**
 * @brief 关闭串口
 * 
 * @param port 端口号
 * @return ql_ret_t 错误码
 */
ql_ret_t ql_uart_close(ql_uart_port_t port);

/**
 * @brief 串口写入数据
 * 
 * @param port 端口号
 * @param data 数据指针
 * @param len 数据长度
 * @return int32_t 在QL_UART_TX_MODE_DMA和QL_UART_TX_MODE_INT模式下：如果错误码为0，则表示执行成功，其它值表示失败.
 *         在QL_UART_TX_MODE_POLL模式下： 错误码为实际发送的字节数
 */
int32_t ql_uart_write(ql_uart_port_t port, uint8_t *data, uint16_t len);

/**
 * @brief 写串口数据，采用阻塞的方式发送，超时退出
 * 
 * @param port 端口号
 * @param data 数据指针
 * @param len 数据长度
 * @param timeout 超时时间
 * @return int32_t 错误码
 */
int32_t ql_uart_write_blocked(ql_uart_port_t port, uint8_t *data, uint16_t len, uint32_t timeout);

/**
 * @brief 读取串口数据
 * 
 * @param port 端口号
 * @param data 存放要读取的数据
 * @param len 要读取的数据长度
 * @return int32_t 实际读取到的数据长度,如果实际长度超过要读取的长度，则返回要读取的长度
 * 
 * @note 如果返回长度为实际读取的长度，可以再读取一次进行判断，是否还有数据需要读取,
 *       如果串口RX设置为阻塞模式的情况下，默认使用 500ms的超时时间，如果需要配置超时时间，
 *       请使用 @see ql_uart_read_blocked 接口
 */
int32_t ql_uart_read(ql_uart_port_t port, uint8_t *data, uint16_t len);

/**
 * @brief 读取串口数据，采用阻塞的方式获取
 * 
 * @param port 端口号
 * @param data 数据指针
 * @param len 数据长度
 * @param timeout 超时时间
 * @return ql_ret_t 错误码
 * 
 * @note 此接口无论 @see ql_uart_rx_mode_t 的设置，都可以使用
 */
int32_t ql_uart_read_blocked(ql_uart_port_t port, uint8_t *data, uint16_t len, uint32_t timeout);

/**
 * @brief 获取接收到数据的长度
 * 
 * @param port 端口号
 * @return int32_t 错误码
 * 
 * @note 此接口多用于异步模式中，串口在完成数据接收的时候，会调用ql_uart_rx_cb回调函数,此时可以获取串口接收到的数据长度。
 */
int32_t ql_uart_get_rx_len(ql_uart_port_t port);

//TODO：可以添加更多扩展接口，包括putc和getc，后期扩展




/**
 * @brief 设置接收回调函数，同时使能RX接收中断
 * 
 * @param port 端口号
 * @param cb 接收回调函数
 * @param param 回调函数的参数
 * @return ql_ret_t 错误码
 * 
 * @note 在 @see ql_uart_open 接口中，不会主动使能中断，需要调用此接口来使能RX中断，同时需要设置RX完成的中断回调函数
 */
ql_ret_t ql_uart_set_rx_cb(ql_uart_port_t port, ql_uart_cb cb, void *param);

/**
 * @brief 设置发送回调函数，同时使能TX发送中断
 * 
 * @param port 端口号
 * @param cb 发送回调函数
 * @param param 回调函数的参数
 * @return ql_ret_t 错误码
 * 
 * @note 在 @see ql_uart_open 接口中，不会主动使能中断，需要调用此接口来使能TX中断，同时需要设置TX完成的中断回调函数
 */
ql_ret_t ql_uart_set_tx_cb(ql_uart_port_t port, ql_uart_cb cb, void *param);

#ifdef __cplusplus
}
#endif
#endif // QL_UART_H
