#ifndef __QL_ASSERT_H__
#define __QL_ASSERT_H__

#include "os/os.h"

#define QL_RETURN_IF_NULL(v, ret)                                                \
    do {                                                                      \
        if (NULL == v) {                                                      \
            os_printf("ERROR: %s:%d " #v " == NULL\r\n", __func__, __LINE__); \
            return ret;                                                       \
        }                                                                     \
    } while (0)

#define QL_RETURN_IF_CONDITION_SATISFIED(condition, ret)                         \
    do {                                                                      \
        if (condition) {                                                      \
            os_printf("ERROR: %s:%d " #condition "\r\n", __func__, __LINE__); \
            return ret;                                                       \
        }                                                                     \
    } while (0)

#define QL_RETURN_IF_FUNC_EXEC_ERR(func, check, err_code)                                     \
    do {                                                                                   \
        int ret = func;                                                                    \
        if (ret != check) {                                                                \
            os_printf("ERROR: %s:%d " #err_code " (ret=%d)\r\n", __func__, __LINE__, ret); \
            return err_code;                                                               \
        }                                                                                  \
    } while (0)

#define QL_PRINT_ERROR(err_code, fmt) \
    "ERROR: %s:%d " #err_code " " #fmt "\r\n", __func__, __LINE__

#endif
