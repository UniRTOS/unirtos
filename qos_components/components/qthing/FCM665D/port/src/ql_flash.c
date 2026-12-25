#include "ql_flash.h"
#include "ql_assert.h"
#include <driver/flash.h>
#include <driver/flash_partition.h>
#include "flash_driver.h"
#include "easyflash.h"
#include "os/os.h"
#include "os/mem.h"

static uint8_t g_is_locked = false;

/**
 * @brief
 *
 * @param key
 * @return ql_ret_t
 *
 *
 * @details 给内部flash上锁，上锁之后调用ql_flash_xxxx 相关接口将无法执行写和擦操作，读不受影响
 *
 * @note 是否硬件层面上锁，这个和具体平台有关，如果平台支持硬件层面的上锁，则进行硬件层面的上锁，如果不支持则软件层面的拦截
 */
ql_ret_t ql_flash_lock(uint32_t key) {
    g_is_locked = true;
    return QL_RET_OK;
}

/**
 * @brief
 *
 * @param key
 * @return ql_ret_t
 */
ql_ret_t ql_flash_unlock(uint32_t key) {
    g_is_locked = false;
    return QL_RET_OK;
}

/**
 * @brief
 *
 * @param offset 相对于 FLASH base 的偏移
 * @param buff 存放读取数据的BUF
 * @param size 需要读取的字节数
 * @return ql_ret_t
 */
ql_ret_t ql_flash_read(uint32_t offset, uint8_t* buff, uint32_t size) {
    QL_RETURN_IF_NULL(buff, QL_RET_ERR);
    // QL_RETURN_IF_FUNC_EXEC_ERR(bk_flash_read_bytes(offset, buff, size), BK_OK, QL_RET_ERR);
    bk_flash_read_bytes(offset, buff, size);
    return QL_RET_OK;
}

/**
 * @brief
 *
 * @param offset 相对于 FLASH base 的偏移
 * @param data 需要写入的数据存放地址
 * @param size 需要写入数据的字节数
 * @return ql_ret_t
 *
 * @note 需要注意页处理和扇区处理,另外在写入之前请先进行擦除操作
 *
 */
ql_ret_t ql_flash_write(uint32_t offset, uint8_t* data, uint32_t size) {
    if (true == g_is_locked) {
        os_printf("WARNING: flash is locked\r\n");
        return QL_RET_ERR;
    }
    QL_RETURN_IF_NULL(data, QL_RET_ERR);
    bk_flash_write_enable();
    // QL_RETURN_IF_FUNC_EXEC_ERR(bk_flash_write_bytes(offset, data, size), BK_OK, QL_RET_ERR);
    bk_flash_write_bytes(offset, data, size);
    return QL_RET_OK;
}

/**
 * @brief
 *
 * @param offset
 * @param size
 * @return ql_ret_t
 */
ql_ret_t ql_flash_verify_erase(uint32_t offset, uint32_t size) {
    if (true == g_is_locked) {
        os_printf("WARNING: flash is locked\r\n");
        return QL_RET_ERR;
    }
    if (size == 0) {
        return QL_RET_OK;
    }
    // QL_RETURN_IF_FUNC_EXEC_ERR(bk_flash_erase_sector(offset), BK_OK, QL_RET_ERR);
    bk_flash_erase_sector(offset);
    return QL_RET_OK;
}

/**
 * @brief
 *
 * @param offset 相对于 FLASH base 的偏移
 * @param size 需要擦除数据的字节数
 * @return ql_ret_t
 *
 * @note 此函数仅支持4K对齐的擦除，如果offset不在4KB对齐的位置，会先读取offset所在的4K数据到RAM中，再擦除offset所在的4K的FLASH，
 * 然后再擦除ram中[offset, offset + len)的数据，最后再写入ram中数据到offset所在4K到FLASH扇区中.具体实现在不同的模组可能略有差异
 *
 *
 */
ql_ret_t ql_flash_erase(uint32_t offset, uint32_t size) {
    char* err;
    uint8_t* font_rbuff = NULL;
    uint8_t* tail_rbuff = NULL;
    if (true == g_is_locked) {
        os_printf("WARNING: flash is locked\r\n");
        return QL_RET_ERR;
    }
    if (size == 0) {
        return QL_RET_OK;
    }
    if (size % 4096 == 0) {
        // QL_RETURN_IF_FUNC_EXEC_ERR(bk_flash_erase_sector(offset), BK_OK, QL_RET_ERR);
        bk_flash_erase_sector(offset);
    }
    else {
        uint32_t sector_count = size / 4096 + 1;
        const uint8_t font_read_len = offset % 4096;
        const uint8_t tail_read_len = 4096 - size;
        font_rbuff = (uint8_t*) os_malloc(font_read_len);
        tail_rbuff = (uint8_t*) os_malloc(tail_read_len);
        if (!font_rbuff || !tail_rbuff) {
            err = "no mem!";
            goto _erase_err;
        }
        memset(font_rbuff, 0x0, font_read_len);
        memset(tail_rbuff, 0x0, tail_read_len);
        if (BK_OK != bk_flash_read_bytes(offset - font_read_len, font_rbuff, font_read_len)) {
            err = "read bytes failed! (font_rbuff)";
            goto _erase_err;
        }
        if (BK_OK != bk_flash_read_bytes(offset + size, tail_rbuff, tail_read_len)) {
            err = "read bytes failed! (tail_rbuff)";
            goto _erase_err;
        }
        for (uint32_t i = 0, addr = offset; i < sector_count; i++) {
            if (BK_OK != bk_flash_erase_sector(addr)) {
                err = "erase sector failed!";
                goto _erase_err;
            }
            addr += 4096;
        }
        bk_flash_write_enable();
        if (BK_OK != bk_flash_write_bytes(offset - font_read_len, font_rbuff, font_read_len)) {
            err = "write bytes failed! (font_rbuff)";
            goto _erase_err;
        }
        if (BK_OK != bk_flash_write_bytes(offset + size, tail_rbuff, tail_read_len)) {
            err = "write bytes failed! (tail_rbuff)";
            goto _erase_err;
        }
    }
    return QL_RET_OK;
_erase_err:
    os_printf(QL_PRINT_ERROR(QL_RET_ERR, (err = % s)), err);
    if (font_rbuff) {
        os_free(font_rbuff);
    }
    if (tail_rbuff) {
        os_free(tail_rbuff);
    }
    return QL_RET_ERR;
}

/**
 * @brief
 *
 * @param key
 * @param value_buf
 * @param buf_len
 * @param *value_len
 * @return int32_t read len
 */
int32_t ql_flash_nv_parttion_read(char* key, void* value_buf, uint32_t buf_len, int32_t* value_len) {
    QL_RETURN_IF_NULL(key, QL_RET_ERR);
    QL_RETURN_IF_NULL(value_buf, QL_RET_ERR);
    QL_RETURN_IF_NULL(value_len, QL_RET_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(buf_len < 0, QL_RET_ERR);
    int32_t read_len = 0;
    char* buff = ef_get_env(key);
    if (buff) {
        *value_len = strlen(buff);
        read_len = MIN(buf_len, *value_len);
        memcpy(value_buf, buff, read_len);
    }
    return read_len;
}

/**
 * @brief
 *
 * @param key
 * @param value_buf
 * @param buf_len
 * @return ql_ret_t
 */
ql_ret_t ql_flash_nv_parttion_write(char* key, void* value_buf, uint32_t buf_len) {
    QL_RETURN_IF_NULL(key, QL_RET_ERR);
    QL_RETURN_IF_NULL(value_buf, QL_RET_ERR);
    QL_RETURN_IF_CONDITION_SATISFIED(buf_len < 0, QL_RET_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(ef_set_env(key, value_buf), EF_NO_ERR, QL_RET_ERR);
    return QL_RET_OK;
}

/**
 * @brief
 *
 * @param key
 * @return ql_ret_t
 */
ql_ret_t ql_flash_nv_parttion_del(char* key) {
    QL_RETURN_IF_NULL(key, QL_RET_ERR);
    QL_RETURN_IF_FUNC_EXEC_ERR(ef_del_env(key), EF_NO_ERR, QL_RET_ERR);
    return QL_RET_OK;
}
