#include "qhal_errorCode.h"
#include "qhal_file.h"
#include "qhal_memory.h"
#include <string.h>
// #define USE_MASTER_SDK
#ifdef USE_MASTER_SDK
#include "ql_fs.h"
QFILE file_handle;
#else
// #include "ff.h"
//static FATFS g_fs;
#endif
#include "qhal_flash.h"

#define FILE_SYS_NO_SUPPORT  //文件系统有问题，直接进行flash读写

#ifdef FILE_SYS_NO_SUPPORT

#define FILE_INDEX_BASE     0x3F9000 //按DM BK_PARTITION_USR_CONFIG_USER分区大小最后0x3000

#define CFG_FILE (qint8_t *)"cfgfile.bin"
#define CFG_FILE_BAK (qint8_t *)"cfgfile_BAK.bin"
#define SUB_FILE (qint8_t *)"cfgfile_SUB.bin"

#define CFG_FILE_MAX_LEN    (0x2000)
#define MODBUS_SUB_FILE_MAX_LEN    (0x1000)

#define FILLE_MAX_CNT              (3)
#define USER_FLASH_BASE_ADDR       (0x236000)
#define CFG_FILE_ADDR       (USER_FLASH_BASE_ADDR + 0x00)  
#define CFG_FILE_BAK_ADDR   (CFG_FILE_ADDR + CFG_FILE_MAX_LEN)
#define SUB_FILE_ADDR       (CFG_FILE_BAK_ADDR + CFG_FILE_MAX_LEN)

typedef struct
{
    qint8_t * file_list;
    quint32_t start_addr;
    quint32_t max_len;
    quint32_t file_seek;
}file_info_t;

file_info_t file_info[FILLE_MAX_CNT] = {{CFG_FILE, CFG_FILE_ADDR, CFG_FILE_MAX_LEN, 0},
                                        {CFG_FILE_BAK, CFG_FILE_BAK_ADDR, CFG_FILE_MAX_LEN, 0},
                                        {SUB_FILE, SUB_FILE_ADDR,  MODBUS_SUB_FILE_MAX_LEN, 0}
                                        };

oprt_ret Qhal_file_init(void)
{
    return OPRT_OK;
}


Qhal_file_t Qhal_file_open(const char *path, qint32_t flags)
{
    for (quint8_t i=0; i<FILLE_MAX_CNT; i++)
    {
        if (0 == memcmp(file_info[i].file_list, path, strlen(path)))
        {
            file_info[i].file_seek = 0;
            return (void*)(i + FILE_INDEX_BASE);
        }
    }
    return NULL;
}

oprt_ret Qhal_file_close(Qhal_file_t file)
{
    if ((quint32_t)file < FILE_INDEX_BASE)
    {
        Qhal_log_output("Invalid file\r\n");
        return OPRT_COM_ERROR;
    }

    file_info[(quint32_t)file - FILE_INDEX_BASE].file_seek = 0;
    //free()
    return OPRT_OK;
}

qint32_t Qhal_file_read(Qhal_file_t file, void *buf, quint32_t len)
{
    if (file_info[(quint32_t)file-FILE_INDEX_BASE].file_seek + len > file_info[(quint32_t)file-FILE_INDEX_BASE].max_len)
    {
        Qhal_log_output("read len:%d err, offset:%d, max:%d\r\n", len, file_info[(quint32_t)file-FILE_INDEX_BASE].file_seek, file_info[(quint32_t)file-FILE_INDEX_BASE].max_len);
    }

    if (OPRT_OK != Qhal_flash_read(file_info[(quint32_t)file-FILE_INDEX_BASE].start_addr + file_info[(quint32_t)file-FILE_INDEX_BASE].file_seek, buf, len))
    {
        Qhal_log_output("failed to read the file\r\n");
        return OPRT_COM_ERROR;
    }
    return len; 
}

qint32_t Qhal_file_write(Qhal_file_t file, void *buf, quint32_t len)
{
    if (0 == file_info[(quint32_t)file-FILE_INDEX_BASE].file_seek)
    {
        Qhal_flash_erase(file_info[(quint32_t)file-FILE_INDEX_BASE].start_addr, file_info[(quint32_t)file-FILE_INDEX_BASE].max_len);
    }
    if (file_info[(quint32_t)file-FILE_INDEX_BASE].file_seek + len > file_info[(quint32_t)file-FILE_INDEX_BASE].max_len)
    {
        Qhal_log_output("write len:%d err, offset:%d, max:%d\r\n", len, file_info[(quint32_t)file-FILE_INDEX_BASE].file_seek, file_info[(quint32_t)file-FILE_INDEX_BASE].max_len);
        return OPRT_COM_ERROR;
    }
    if (OPRT_OK != Qhal_flash_write(file_info[(quint32_t)file-FILE_INDEX_BASE].start_addr + file_info[(quint32_t)file-FILE_INDEX_BASE].file_seek, buf, len))
    {
        Qhal_log_output("failed to write the file\r\n");
        return OPRT_COM_ERROR;
    }
    return len;
}


oprt_ret Qhal_file_seek(Qhal_file_t file, qint64_t offs, qint32_t whence)
{
    if ((quint32_t)file < FILE_INDEX_BASE)
    {
        Qhal_log_output("Invalid file\r\n");
        return OPRT_COM_ERROR;
    }

    if(whence != QHAL_SEEK_SET)
    {
        Qhal_log_output("file only support QHAL_SEEK_SET, err:%d\r\n", whence);
        return OPRT_COM_ERROR;
    }
    else 
    {
        if (offs >= file_info[(quint32_t)file-FILE_INDEX_BASE].max_len)
        {
            Qhal_log_output("failed to seek the file\r\n");
            return OPRT_COM_ERROR;
        }
    }
    file_info[(quint32_t)file-FILE_INDEX_BASE].file_seek = offs;
    return OPRT_OK;
}

oprt_ret Qhal_file_tell(Qhal_file_t file)
{
    return file_info[(quint32_t)file-FILE_INDEX_BASE].file_seek;
}

qint32_t Qhal_file_getSize(const char *filepath)
{
    return OPRT_NOT_SUPPORTED;
}

oprt_ret Qhal_file_truncate(Qhal_file_t file, qint32_t len)
{
    UNUSED(file);
    UNUSED(len);
    return OPRT_NOT_SUPPORTED;
}

oprt_ret Qhal_file_access(const char *filepath, qint32_t mode)
{
    UNUSED(filepath);
    UNUSED(mode);
    return OPRT_NOT_SUPPORTED;
}

#else 
oprt_ret Qhal_file_init(void)
{
    #ifndef USE_MASTER_SDK
    int ret = 0;
    Qhal_mem_memset((void *)&g_fs, 0x00, sizeof(FATFS));
    char fs_buf[1024] = {0};
    if((ret = f_mount(&g_fs, "FLASH:/", 1)) != FR_OK)
    {
        if((ret = f_mkfs("FLASH:/",NULL, fs_buf, sizeof(fs_buf))) != FR_OK)
        {
            Qhal_log_output(  "fail to init fat fs[%d]...\n", ret);
            return OPRT_COM_ERROR;
        }else
        {
            Qhal_log_output(  "make fat fs successful...\n");
            f_mount(&g_fs, "FLASH:/", 1);
            return OPRT_OK;
        }
    }else{
        Qhal_log_output( "mount fat fs successful...\n");
    }
    #endif
    return OPRT_OK;
}

oprt_ret Qhal_file_deInit(void)
{
    return OPRT_NOT_SUPPORTED;
}

Qhal_file_t Qhal_file_open(const char *path, qint32_t flags)
{
#ifdef USE_MASTER_SDK
    if(flags == QHAL_O_RDONLY)
    {
        file_handle = ql_fopen(path,"r");
        return (Qhal_file_t)file_handle;
    }
    else if(flags == QHAL_O_WRONLY)
    {
        file_handle = ql_fopen(path,"w");
        return (Qhal_file_t)file_handle;
    }
    else if(flags == QHAL_O_RDWR || flags == QHAL_O_CREAT)
    {
        file_handle = ql_fopen(path,"w+");
        return (Qhal_file_t)file_handle;
    }
    else
    {
        return NULL;
    }
#else
    static qbool initFlag = FALSE;
    int ret = 0;

    if(FALSE == initFlag)
    {
        if(OPRT_OK == Qhal_file_init())
        {
            initFlag = TRUE;
        }
        else
        {
            Qhal_log_output("222222222222222:%d\n");
            return NULL;
        }
    }
    FIL    *fd = Qhal_mem_calloc(sizeof(FIL),sizeof(char));
    if(NULL == path)
    {
        Qhal_log_output("3333333333333333:%d\n");
        return NULL;
    }
    char fileName[64] = {0};
    Qhal_mem_memset(fileName,0,sizeof(fileName));
    snprintf(fileName,sizeof(fileName),"FLASH:/%s",path);

    if(flags & QHAL_O_RDWR)
    {
        ret = f_open(fd, fileName, FA_READ | FA_WRITE|((flags & QHAL_O_CREAT)? FA_CREATE_ALWAYS: 0));
    }
    else if(flags & QHAL_O_WRONLY)
    {
        ret = f_open(fd, fileName, FA_WRITE|((flags & QHAL_O_CREAT)? FA_CREATE_ALWAYS: 0));
    }
    else
    {
        ret = f_open(fd, fileName, FA_READ|((flags & QHAL_O_CREAT)? FA_CREATE_ALWAYS: 0));
    }
    if(ret != FR_OK)
    {
        Qhal_log_output("open filead:%d\n", ret);
        return NULL;
    }
    Qhal_log_output("4444444444444444:%d\n", (Qhal_file_t)fd);
    return (Qhal_file_t)fd;
#endif
}

oprt_ret Qhal_file_close(Qhal_file_t file)
{
#ifdef USE_MASTER_SDK
    qint32_t ret;
    ret = ql_fclose((QFILE)file);
    if(ret != 0)
    {
        Qhal_log_output("failed to close file\r\n");
        return OPRT_COM_ERROR;
    }
#else
    int ret = f_close((FIL *)file);
    if(ret != FR_OK)
    {
        Qhal_log_output("failed to close the file\r\n");
        return OPRT_COM_ERROR;
    }
    Qhal_mem_free((FIL *)file);
#endif
    return OPRT_OK;
}

qint32_t Qhal_file_read(Qhal_file_t file, void *buf, quint32_t len)
{
#ifdef USE_MASTER_SDK
    qint32_t ret;
    ret = ql_fread(buf,len,1,(QFILE)file);
    if(ret != 0)
    {
        Qhal_log_output("failed to read the file\r\n");
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
#else
    unsigned int  rw_len = 0;
    int ret = f_read((FIL *)file,buf, len, &rw_len);
    if(ret != FR_OK)
    {
        Qhal_log_output("failed to read the file\r\n");
        return OPRT_FILE_READ_FAILED;
    }
    Qhal_log_output("read the file len:%d-%d\r\n", len, rw_len);
    return rw_len;
#endif
}

oprt_ret Qhal_file_write(Qhal_file_t file, void *buf, quint32_t len)
{
#ifdef USE_MASTER_SDK
    qint32_t ret;
    ret = ql_fwrite(buf,len,1,(QFILE)file);
    if(ret != 0)
    {
        Qhal_log_output("failed to write the file\r\n");
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
#else
    unsigned int  rw_len = 0;
    int ret = f_write((FIL *)file, buf, len, &rw_len);
    if(ret != FR_OK)
    {
        Qhal_log_output("failed to write the file\r\n");
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
#endif
}

oprt_ret Qhal_file_unlink(const char *path)
{
#ifdef USE_MASTER_SDK
    qint32_t ret;
    ret = ql_remove(path);
    if(ret != 0)
    {
        Qhal_log_output("failed to unlink the file\r\n");
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
#else
    return OPRT_NOT_SUPPORTED;
#endif
}

oprt_ret Qhal_file_sync(Qhal_file_t file)
{
#ifdef USE_MASTER_SDK
    qint32_t ret;
    ret = ql_fsync((QFILE)file);
    if(ret != 0)
    {
        Qhal_log_output("failed to file sync\r\n");
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
#else
    return OPRT_NOT_SUPPORTED;
#endif
}

char *Qhal_file_gets(char *buf, qint32_t len, Qhal_file_t file)
{
    UNUSED(file);
    UNUSED(buf);
    UNUSED(len);
    return NULL;
}

qint32_t Qhal_file_eof(Qhal_file_t file)
{
    UNUSED(file);
    return OPRT_NOT_SUPPORTED;
}

oprt_ret Qhal_file_seek(Qhal_file_t file, qint64_t offs, qint32_t whence)
{
#ifdef USE_MASTER_SDK
    qint32_t ret;
    ret = ql_fseek((QFILE)file,offs,whence);  
    if(ret != 0)
    {
        Qhal_log_output("failed to file seek\r\n");
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
#else
    int facePlace = 0;
    if(whence == QHAL_SEEK_SET)
    {
        facePlace = 0;
    }
    else if(whence == QHAL_SEEK_CUR)
    {
        facePlace = f_tell((FIL *)file);
    }
    else 
    {
        facePlace = f_size((FIL *)file);
    }
    int ret = f_lseek((FIL *)file,facePlace + offs);
    if(ret != FR_OK)
    {
        Qhal_log_output("failed to seek the file\r\n");
        return OPRT_COM_ERROR;
    }
    return OPRT_OK;
#endif
}

qint64_t Qhal_file_tell(Qhal_file_t file)
{
#ifdef USE_MASTER_SDK
    return ql_ftell((QFILE)file);
#else
    return f_tell((FIL *)file);
#endif
}

qint32_t Qhal_file_getSize(const char *filepath)
{
    UNUSED(filepath);
#ifdef USE_MASTER_SDK
    ql_fsize(file_handle);
    return OPRT_OK;
#else
    return OPRT_NOT_SUPPORTED;
#endif
}

oprt_ret Qhal_file_truncate(Qhal_file_t file, qint32_t len)
{
    UNUSED(file);
    UNUSED(len);
    return OPRT_NOT_SUPPORTED;
}

oprt_ret Qhal_file_access(const char *filepath, qint32_t mode)
{
    UNUSED(filepath);
    UNUSED(mode);
    return OPRT_NOT_SUPPORTED;
}

qint32_t Qhal_file_getc(Qhal_file_t file)
{
    UNUSED(file);
    return OPRT_NOT_SUPPORTED;
}

oprt_ret Qhal_file_flush(Qhal_file_t file)
{
    UNUSED(file);
    return OPRT_NOT_SUPPORTED;
}

void Qhal_file_test(void)
{
    static FATFS fs;
    static char fs_buf[FF_MAX_SS] = {0};
    int fs_ret = 0;
    FIL    fd;
    unsigned int  rw_len = 0;
    char read_buf[10] = {0};

    Qhal_log_output("init fat fs...\n");
    memset((void *)&fs, 0x00, sizeof(FATFS));
    if((fs_ret = f_mount(&fs, "FLASH:/", 1)) != FR_OK){
        if((fs_ret = f_mkfs("FLASH:/",NULL, fs_buf, sizeof(fs_buf))) != FR_OK){
            Qhal_log_output("fail to init fat fs[%d]...\n", fs_ret);
        }else{
            Qhal_log_output("make fat fs successful...\n");
            f_mount(&fs, "FLASH:/", 1);
        }
    }else{
        Qhal_log_output("mount fat fs successful...\n");
    }

    fs_ret = f_open(&fd, "FLASH:/1.txt", FA_READ|FA_WRITE | FA_CREATE_ALWAYS);
	if(fs_ret != FR_OK ){
		goto end;
	}
    fs_ret = f_write(&fd,"1234567890",10,&rw_len);
    f_close(&fd);
    if(fs_ret != FR_OK){
        goto end;
    }
    fs_ret = f_open(&fd, "FLASH:/1.txt", FA_READ  | FA_OPEN_EXISTING);
	if(fs_ret != FR_OK ){
		goto end;
	}
    fs_ret = f_read(&fd,read_buf, 10, &rw_len);
    f_close(&fd);
    if(fs_ret != FR_OK){
        goto end;
    }
    Qhal_log_output("read_buf:%s\n", read_buf);
end:
;
}
#endif