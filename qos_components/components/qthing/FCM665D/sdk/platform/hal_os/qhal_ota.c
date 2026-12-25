#include "qhal_errorCode.h"
#include "qhal_ota.h"
#include "qhal_system.h"
#include "qhal_flash.h"
#include "qhal_memory.h"
#include "qhal_system.h"
#include "ql_os.h"
#include "driver/flash.h"
#include "modules/ota.h"
#include "qhal_system.h"
#include "ql_flash.h"
#define QHAL_FLASH_OTA_MODULE_OFFSET 1024
quint32_t g_ota_address = 0 ,g_ota_size = 0;
quint32_t Qhal_ota_getMaxSize(Qhal_otaType_e type)
{
	if (type > QHAL_OTA_TYPE_MCU)
	{
		return OPRT_INVALID_PARM;
	}
	//FOTA/SOTA存储在同一区域
	Qhal_flash_partitionInfo_t info;
	if(OPRT_OK != Qhal_flash_getPartitionInfo(QHAL_FLASH_PARTITION_TYPE_SOTA,&info))
	{
		return OPRT_COM_ERROR;
	}
	quint32_t  size = type == QHAL_OTA_TYPE_MODULE?info.size:info.size - QHAL_FLASH_OTA_MODULE_OFFSET;
	return size;
}

oprt_ret Qhal_ota_start(Qhal_otaType_e type, quint8_t pdpcid, Qhal_ota_file_info_t info[], quint8_t count, char *sourceVer, char *targetVer)
{
	UNUSED(pdpcid);
	UNUSED(info);
	UNUSED(count);
	UNUSED(sourceVer);
	UNUSED(targetVer);
	if (type > QHAL_OTA_TYPE_MCU)
	{
		return OPRT_INVALID_PARM;
	}
	Qhal_flash_partitionInfo_t partinfo;
	if(OPRT_OK != Qhal_flash_getPartitionInfo(QHAL_FLASH_PARTITION_TYPE_SOTA,&partinfo))
	{
		return OPRT_COM_ERROR;
	}
	if(type == QHAL_OTA_TYPE_MODULE)
	{
		g_ota_address = partinfo.start_addr;
		g_ota_size = partinfo.size;
	}
	else
	{
		g_ota_address = partinfo.start_addr + QHAL_FLASH_OTA_MODULE_OFFSET;
		g_ota_size = partinfo.size - QHAL_FLASH_OTA_MODULE_OFFSET;
	}

	return Qhal_flash_erase(g_ota_address,g_ota_size);
}
oprt_ret Qhal_ota_process(Qhal_otaType_e type, quint32_t offset, quint8_t *data, quint32_t len)
{
	UNUSED(type);
    UNUSED(offset);
	UNUSED(data);
    UNUSED(len);
	if (NULL == data || 0 == len || type > QHAL_OTA_TYPE_MCU)
	{
		return OPRT_INVALID_PARM;
	}

	Qhal_flash_partitionInfo_t partinfo;
	if(0 == g_ota_size)
	{
		if(OPRT_OK != Qhal_flash_getPartitionInfo(QHAL_FLASH_PARTITION_TYPE_SOTA,&partinfo))
		{
			return OPRT_COM_ERROR;
		}
		if(type == QHAL_OTA_TYPE_MODULE)
		{
			g_ota_address = partinfo.start_addr;
			g_ota_size = partinfo.size;
		}
		else
		{
			g_ota_address = partinfo.start_addr + QHAL_FLASH_OTA_MODULE_OFFSET;
			g_ota_size = partinfo.size - QHAL_FLASH_OTA_MODULE_OFFSET;
		}
	}
	
	if(len+offset > g_ota_size)
	{
		return OPRT_INVALID_PARM;
	}
	return Qhal_flash_write(g_ota_address+offset,data,len);

}

oprt_ret Qhal_ota_end(qbool reset)
{
	if(TRUE == reset)
	{
		Qhal_system_reset();
	} 
	return OPRT_OK;
}

oprt_ret Qhal_ota_getData(Qhal_otaType_e type, quint32_t offset, quint8_t *data, quint32_t len)
{
	quint32_t ota_address;
	Qhal_flash_partitionInfo_t partinfo;
	if(OPRT_OK != Qhal_flash_getPartitionInfo(QHAL_FLASH_PARTITION_TYPE_SOTA,&partinfo))
	{
		return OPRT_COM_ERROR;
	}
	ota_address = type == QHAL_OTA_TYPE_MODULE?partinfo.start_addr:partinfo.start_addr + QHAL_FLASH_OTA_MODULE_OFFSET;

	return Qhal_flash_read(ota_address + offset,data,len);
}
