/**
 * @file qhal_prdtest.h
 * @version 0.0.1
 * @date 2023.03.02
 * @brief the implements of product test module
 * @note All APIs in this document are optional for adaptation.
 * @copyright Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 */

#ifndef __QHAL_PRDTEST_H__
#define __QHAL_PRDTEST_H__

#include "qhal_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief Product test command structure
     */
    typedef struct
    {
        const char *name;                                                                  /**< Command name (used to invoke the command) */
        const char *help;                                                                  /**< Help text describing the command usage */
        void (*function)(char *pcWriteBuffer, int xWriteBufferLen, int argc, char **argv); /**< Function pointer to the command implementation */
    } Qhal_prdtestCmd_t;

    /**
     * @brief Register a command for the product test module
     * @param[in] command Pointer to the command structure array to be registered
     * @param[in] command_num Number of commands in the command array
     * @return Operation result, OPRT_OK indicates success, other values indicate failure (refer to qhal_errorCode.h)
     * @note This function registers new commands in the product test module, allowing them to be executed during testing.
     *       Each command consists of a name, help text, and function pointer to the implementation.
     *       The registered commands can be invoked through the product test interface.
     * @note LTE_AT(optional) LTE_Open(optional) WIFI_HEX(optional) WIFI_Open(optional) BLE_HEX(optional) BLE_Open(optional)
     */
    oprt_ret Qhal_prdtest_register(Qhal_prdtestCmd_t *command, quint16_t command_num);

#ifdef __cplusplus
}
#endif

#endif /* __QHAL_PRDTEST_H__ */