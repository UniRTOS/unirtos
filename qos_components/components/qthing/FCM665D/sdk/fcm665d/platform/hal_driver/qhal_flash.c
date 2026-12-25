#include "qhal_flash.h"
#include "qhal_errorCode.h"
#include "ql_flash.h"
#include "qhal_log.h"
#include "ql_os.h"
#include "driver/flash.h"
#include "modules/ota.h"

#define USE_FLASH_SIZE 0x11000  //按DM BK_PARTITION_USR_CONFIG_USER分区大小
#define erase_size 0x1000
extern void bk_task_wdt_feed(void);
oprt_ret Qhal_flash_read(quint32_t addr, quint8_t *dst, quint32_t size)
{
    qint32_t ret;
    if (NULL == dst)
    {
        return OPRT_INVALID_PARM;
    }
    ret = bk_flash_read_bytes(addr,dst,size);
    if(0 != ret)
    {
        Qhal_log_output("-----------------flash read error\r\n");
        return OPRT_COM_ERROR;
    }

    return  OPRT_OK;
}

oprt_ret Qhal_flash_write(quint32_t addr, quint8_t *src, quint32_t size)
{
    qint32_t ret;
    if (NULL == src)
    {
        return OPRT_INVALID_PARM;
    }
    // bk_task_wdt_feed();
    bk_flash_set_protect_type(FLASH_PROTECT_NONE);
	ret = bk_flash_write_bytes(addr,(quint8_t *)src,size);
    bk_flash_set_protect_type(FLASH_PROTECT_ALL);
    if(0 != ret)
    {
        Qhal_log_output("--------------flash write error\r\n");
        return OPRT_COM_ERROR;
    }
    return  OPRT_OK;
}

oprt_ret Qhal_flash_erase(quint32_t addr, quint32_t size)
{
    UNUSED(size);
    qint32_t num_sectors;
    if (0 == size)
    {
        return OPRT_INVALID_PARM;
    }
    // bk_task_wdt_feed();
    num_sectors = (size + erase_size - 1) / erase_size;
    bk_flash_set_protect_type(FLASH_PROTECT_NONE);
    for (quint32_t i = 0; i < num_sectors; ++i)
    {
        bk_flash_erase_sector(addr + i * erase_size);
    }
	bk_flash_set_protect_type(FLASH_PROTECT_ALL);
    return  OPRT_OK;
}

oprt_ret Qhal_flash_getPartitionInfo(Qhal_flash_paritionType_e type, Qhal_flash_partitionInfo_t *info)
{
    if ((type > QHAL_FLASH_PARTITION_TYPE_MAX) || (info == NULL))
    {
        return OPRT_INVALID_PARM;
    }
    quint32_t statrt_address = 0;
    bk_logic_partition_t *user_info = NULL;
    user_info = bk_flash_partition_get_info(BK_PARTITION_USR_CONFIG);
    statrt_address = user_info->partition_start_addr + 0x1000;
    switch (type)
    {
        case QHAL_FLASH_PARTITION_TYPE_QTHSDK_CONFIG:
            info->block_size = 0x1000;
            info->start_addr = statrt_address;
            info->size = 0x1000;
            info->facePartition = 0;
            break;
        case QHAL_FLASH_PARTITION_TYPE_QTHSDK_CONFIG_BAK:
            info->block_size = 0x1000;
            info->start_addr = statrt_address + 0x1000;
            info->size = 0x1000;
            info->facePartition = 1;
            break;
        case QHAL_FLASH_PARTITION_TYPE_APP:
            info->start_addr = statrt_address + 0x2000;
            info->block_size = 0x1000;
            info->size = 0x1000;
            info->facePartition = 2;
            break;
        case QHAL_FLASH_PARTITION_TYPE_FREE:
            info->start_addr = statrt_address + 0x3000;
            info->block_size = 0x1000;
            info->size = USE_FLASH_SIZE - info->start_addr - 0x3000;
            info->facePartition = 3;
            break;
        case QHAL_FLASH_PARTITION_TYPE_SOTA:
        {
            bk_logic_partition_t *ota_info = NULL;
            ota_info = bk_flash_partition_get_info(BK_PARTITION_OTA);
            info->start_addr = ota_info->partition_start_addr;
            info->block_size = 0x1000;
            info->size = ota_info->partition_length;
            info->facePartition = 4;
            break;
        }
        default:
            return OPRT_NOT_SUPPORTED;
    }
    return OPRT_OK;

}

