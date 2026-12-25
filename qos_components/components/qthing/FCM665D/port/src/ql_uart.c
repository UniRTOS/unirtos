#include "ql_uart.h"
#include "ql_assert.h"
#include <driver/uart.h>
#include "bk_uart.h"
#include "uart_statis.h"

#define QL_UART_LOG                 os_printf

#define ADD_UART_MAP_ITEM(uart_num, uart_id) \
    [uart_num] = {uart_id}

static const ql_uart_map_t ql_uart_map[QL_UART_PORT_MAX] = {
    ADD_UART_MAP_ITEM(QL_UART_PORT_0, UART_ID_0),
    ADD_UART_MAP_ITEM(QL_UART_PORT_1, UART_ID_1),
    ADD_UART_MAP_ITEM(QL_UART_PORT_2, UART_ID_2),
};

static inline uart_id_t ql_uart_port2uart_id(ql_uart_port_t uart_port) {
    // TODO: covert the ql_uart_port_t to uart_id_t for bk7258
    return ql_uart_map[uart_port].uart_id;
}

static ql_uart_config_t uart_config[QL_UART_PORT_MAX] = { 0 };

/**
 * @brief 设置串口波特率
 *
 * @param port
 * @param baudrate
 * @return ql_ret_t
 *
 * @note 次接口设置串口波特率，次接口用于调整串口初始化之后的波特率调整
 *
 */
ql_ret_t ql_uart_set_baudrate(ql_uart_port_t port, uint32_t baudrate) {
    QL_RETURN_IF_CONDITION_SATISFIED(port >= QL_UART_PORT_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(baudrate > QL_UART_BAUDRATE_MAX, QL_UART_INVALID_PARAM_ERR);
    uart_id_t uart_id = ql_uart_port2uart_id(port);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_uart_set_baud_rate(uart_id, baudrate), BK_OK, QL_UART_EXECUTE_ERR);
    return QL_UART_SUCCESS;
}

/**
 * @brief
 *
 * @param port
 * @param cfg
 * @return ql_ret_t
 */
ql_ret_t ql_uart_set_dcbconfig(ql_uart_port_t port, ql_uart_config_t* cfg) {
    QL_RETURN_IF_CONDITION_SATISFIED(port >= QL_UART_PORT_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_NULL(cfg, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(cfg->baudrate >= QL_UART_BAUDRATE_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(cfg->data_bit >= QL_UART_DATABIT_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(cfg->stop_bit >= QL_UART_STOPBIT_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(cfg->parity >= QL_UART_PARITY_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(cfg->flow_ctrl >= QL_UART_FC_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(cfg->tx_mode >= QL_UART_TX_MODE_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(cfg->rx_mode >= QL_UART_RX_MODE_MAX, QL_UART_INVALID_PARAM_ERR);
    memset(&uart_config[port], 0x0, sizeof(ql_uart_config_t));
    memcpy(&uart_config[port], cfg, sizeof(ql_uart_config_t));
    return QL_UART_SUCCESS;
}

/**
 * @brief
 *
 * @param port
 * @param cfg
 * @return ql_ret_t
 */
ql_ret_t ql_uart_get_dcbconfig(ql_uart_port_t port, ql_uart_config_t* cfg) {
    QL_RETURN_IF_CONDITION_SATISFIED(port >= QL_UART_PORT_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_NULL(cfg, QL_UART_INVALID_PARAM_ERR);
    memset(cfg, 0x0, sizeof(ql_uart_config_t));
    memcpy(cfg, &uart_config[port], sizeof(ql_uart_config_t));
    return QL_UART_SUCCESS;
}

/**
 * @brief 打开串口
 *
 * @param port
 * @return ql_ret_t
 *
 * @note 此接口不会使能TX或者RX的中断，具体参加 @see ql_uart_set_rx_cb 和 @see ql_uart_set_tx_cb
 */
ql_ret_t ql_uart_open(ql_uart_port_t port) {
    QL_RETURN_IF_CONDITION_SATISFIED(port >= QL_UART_PORT_MAX, QL_UART_INVALID_PARAM_ERR);
    uart_config_t uart_cfg = { 0 };
    uart_id_t uart_id = ql_uart_port2uart_id(port);
    uart_cfg.baud_rate = (uint32_t) uart_config[port].baudrate;
    uart_cfg.data_bits = uart_config[port].data_bit;
    uart_cfg.parity = uart_config[port].parity;
    uart_cfg.stop_bits = uart_config[port].stop_bit;
    uart_cfg.flow_ctrl = uart_config[port].flow_ctrl;
    uart_cfg.src_clk = UART_SCLK_XTAL_26M;
    if (QL_UART_TX_MODE_DMA == uart_config[port].tx_mode) {
        uart_cfg.tx_dma_en = 1;
    }
    if (QL_UART_RX_MODE_DMA == uart_config[port].rx_mode) {
        uart_cfg.rx_dma_en = 1;
    }
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_uart_init(uart_id, &uart_cfg), BK_OK, QL_UART_EXECUTE_ERR);
    /* 2024/09/20 Bob.Xian BK7258需要把RX中断打开才读得到数据 */
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_uart_enable_rx_interrupt(uart_id), BK_OK, QL_UART_EXECUTE_ERR);
    return QL_UART_SUCCESS;
}

/**
 * @brief
 *
 * @param port
 * @return ql_ret_t
 */
ql_ret_t ql_uart_close(ql_uart_port_t port) {
    QL_RETURN_IF_CONDITION_SATISFIED(port >= QL_UART_PORT_MAX, QL_UART_INVALID_PARAM_ERR);
    uart_id_t uart_id = ql_uart_port2uart_id(port);
    bk_uart_disable_rx_interrupt(uart_id);
    bk_uart_disable_tx_interrupt(uart_id);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_uart_register_rx_isr(uart_id, NULL, NULL), BK_OK, QL_UART_EXECUTE_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_uart_register_tx_isr(uart_id, NULL, NULL), BK_OK, QL_UART_EXECUTE_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_uart_deinit(uart_id), BK_OK, QL_UART_EXECUTE_ERR);
    return QL_UART_SUCCESS;
}

/**
 * @brief
 *
 * @param port
 * @param data
 * @param len
 * @return int32_t 在QL_UART_TX_MODE_DMA和QL_UART_TX_MODE_INT模式下：如果返回值为0，则表示执行成功，其它至失败.
 *         在QL_UART_TX_MODE_POLL模式下： 返回值为实际发送的字节数
 */
int32_t ql_uart_write(ql_uart_port_t port, uint8_t* data, uint16_t len) {
    QL_RETURN_IF_CONDITION_SATISFIED(port >= QL_UART_PORT_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_NULL(data, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(!len, QL_UART_INVALID_PARAM_ERR);
    uart_id_t uart_id = ql_uart_port2uart_id(port);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_uart_write_bytes(uart_id, data, len), BK_OK, QL_UART_EXECUTE_ERR);
    return len;
}

/**
 * @brief 写串口数据，采用阻塞的方式发送，超时退出
 *
 * @param port
 * @param data
 * @param len
 * @param timeout
 * @return int32_t
 */
int32_t ql_uart_write_blocked(ql_uart_port_t port, uint8_t* data, uint16_t len, uint32_t timeout) {
    (void) timeout;
    QL_RETURN_IF_CONDITION_SATISFIED(port >= QL_UART_PORT_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_NULL(data, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(!len, QL_UART_INVALID_PARAM_ERR);
    uart_id_t uart_id = ql_uart_port2uart_id(port);
    uint16_t actual_len = 0;
    for (; actual_len < len; actual_len++) {
        if (BK_OK != uart_write_byte(uart_id, ((uint8*) data)[actual_len])) {
            break;
        }
    }
    return actual_len;
}

/**
 * @brief
 *
 * @param port
 * @param data 存放要读取的数据
 * @param len  要读取的数据数据长度
 * @return int32_t  实际读取到的数据长度,如果实际长度超过要读取的长度，则返回要读取的长度
 *
 * @note 如果返回长度为实际读取的长度，可以再读取一次进行判断，是否还有数据需要读取,
 *       如果串口RX设置为阻塞模式的情况下，默认使用 500ms的超时时间，如果需要配置超时时间，
 *       请使用 @see ql_uart_read_blocked 接口
 */
extern bk_err_t bk_uart_read_bytes_for_ql(uart_id_t id, void *data, uint32_t size, uint32_t timeout_ms, uint8_t use_dma);
int32_t ql_uart_read(ql_uart_port_t port, uint8_t* data, uint16_t len) {
    QL_RETURN_IF_CONDITION_SATISFIED(port >= QL_UART_PORT_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_NULL(data, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(!len, QL_UART_INVALID_PARAM_ERR);
    uart_id_t uart_id = ql_uart_port2uart_id(port);
    int ret = bk_uart_read_bytes_for_ql(uart_id, data, len, 500, 1);
    if (ret >= BK_OK) {
        return ret;
    }
    else {
        os_printf(QL_PRINT_ERROR(QL_UART_EXECUTE_ERR, (ret = % d)), ret);
        return QL_UART_EXECUTE_ERR;
    }
}

/**
 * @brief 读取串口数据，采用阻塞的方式获取
 *
 * @param port
 * @param data
 * @param len
 * @param timeout
 * @return int32_t
 *
 * @note 此接口无论 @see ql_uart_rx_mode_e 的设置，都可以使用
 */
int32_t ql_uart_read_blocked(ql_uart_port_t port, uint8_t* data, uint16_t len, uint32_t timeout) {
    QL_RETURN_IF_CONDITION_SATISFIED(port >= QL_UART_PORT_MAX, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_NULL(data, QL_UART_INVALID_PARAM_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(!len, QL_UART_INVALID_PARAM_ERR);
    uart_id_t uart_id = ql_uart_port2uart_id(port);
    int ret = bk_uart_read_bytes_for_ql(uart_id, data, len, timeout, 0);
    if (ret >= BK_OK) {
        return ret;
    }
    else {
        os_printf(QL_PRINT_ERROR(QL_UART_EXECUTE_ERR, (ret = % d)), ret);
        return QL_UART_EXECUTE_ERR;
    }
}

/**
 * @brief 获取接收到数据的长度
 *
 * @param port
 * @return int32_t
 *
 * @note 此接口多用于异步模式中，串口在完成数据接收的时候，会调用ql_uart_rx_cb回调函数,此时可以获取串口接收到的数据长度。
 */
extern uint32_t bk_uart_get_rx_len_for_ql(uart_id_t id);
int32_t ql_uart_get_rx_len(ql_uart_port_t port) {
    QL_RETURN_IF_CONDITION_SATISFIED(port >= QL_UART_PORT_MAX, QL_UART_INVALID_PARAM_ERR);
    uart_id_t uart_id = ql_uart_port2uart_id(port);
    uint32_t len = bk_uart_get_rx_len_for_ql(uart_id);
    if (len >= BK_OK) {
        return len;
    }
    else {
        os_printf(QL_PRINT_ERROR(QL_UART_EXECUTE_ERR, (ret = % d)), len);
        return QL_UART_EXECUTE_ERR;
    }
}

/**
 * @brief 设置接收回调函数，同时使能RX接收中断
 *
 * @param port
 * @param cb
 * @param param
 * @return ql_ret_t
 *
 * @note 在 @see ql_uart_open 接口中，不会主动使能中断，需要调用此接口来使能RX中断，同时需要设置RX完成的中断回调函数
 */
ql_ret_t ql_uart_set_rx_cb(ql_uart_port_t port, ql_uart_cb cb, void* param) {
    QL_RETURN_IF_CONDITION_SATISFIED(port >= QL_UART_PORT_MAX, QL_UART_INVALID_PARAM_ERR);
    uart_id_t uart_id = ql_uart_port2uart_id(port);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_uart_register_rx_isr(uart_id, (uart_isr_t) cb, param), BK_OK, QL_UART_EXECUTE_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_uart_enable_rx_interrupt(uart_id), BK_OK, QL_UART_EXECUTE_ERR);
    return QL_UART_SUCCESS;
}

/**
 * @brief
 *
 * @param port
 * @param cb
 * @param param
 * @return ql_ret_t
 */
ql_ret_t ql_uart_set_tx_cb(ql_uart_port_t port, ql_uart_cb cb, void* param) {
    QL_RETURN_IF_CONDITION_SATISFIED(port >= QL_UART_PORT_MAX, QL_UART_INVALID_PARAM_ERR);
    uart_id_t uart_id = ql_uart_port2uart_id(port);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_uart_register_tx_isr(uart_id, (uart_isr_t) cb, param), BK_OK, QL_UART_EXECUTE_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(bk_uart_enable_tx_interrupt(uart_id), BK_OK, QL_UART_EXECUTE_ERR);
    return QL_UART_SUCCESS;
}
