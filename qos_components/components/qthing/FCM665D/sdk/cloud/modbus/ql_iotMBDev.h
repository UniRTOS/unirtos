#ifndef __QIOT_MB_DEV_H__
#define __QIOT_MB_DEV_H__
#include "qth_config.h"
#include "quos_config.h"
#include "quos_twll.h"
#include "quos_ttlv.h"
#include "quos_socket.h"

#if (1 == CONFIG_CLOUD_ENABLE_MODBUS)
#define MODBUS_DATA_MINSIZE 5

#define MODBUS_EVENT_FLOAT_PRECISION 0.000001

enum
{
    QIOT_MB_DEVTYPE_SINGLE = 0,
    QIOT_MB_DEVTYPE_GATEWAY = 1,
};

enum
{
    QIOT_MB_VALUETYPE_BOOL,
    QIOT_MB_VALUETYPE_INT,
    QIOT_MB_VALUETYPE_FLOAT,
    QIOT_MB_VALUETYPE_DOUBLE,
    QIOT_MB_VALUETYPE_BYTE,
};

/* 物模型 */
enum
{
    QIOT_MB_DATETYPE_INT16 = 0,
    QIOT_MB_DATETYPE_UINT16 = 1,
    QIOT_MB_DATETYPE_INT32 = 2,
    QIOT_MB_DATETYPE_UINT32 = 3,
    QIOT_MB_DATETYPE_INT64 = 4,
    QIOT_MB_DATETYPE_UINT64 = 5,
    QIOT_MB_DATETYPE_FLOAT = 6,
    QIOT_MB_DATETYPE_DOUBLE = 7,
    QIOT_MB_DATETYPE_BOOL = 8,
    QIOT_MB_DATETYPE_BYTE = 9,
};

enum
{
    QIOT_MBFUNC_0X01 = 0X01, /* 读线圈 */
    QIOT_MBFUNC_0X02 = 0X02, /* 读离散量 */
    QIOT_MBFUNC_0X03 = 0X03, /* 读保持寄存器 */
    QIOT_MBFUNC_0X04 = 0X04, /* 读输入寄存器 */
    QIOT_MBFUNC_0X05 = 0X05, /* 写单个线圈 */
    QIOT_MBFUNC_0X06 = 0X06, /* 写单个寄存器 */
    QIOT_MBFUNC_0X0F = 0X0F, /* 写多个线圈 */
    QIOT_MBFUNC_0X10 = 0X10, /* 写多个寄存器 */
    QIOT_MBFUNC_0X64 = 0x64, /* 自定义功能码-- 查询从机版本号 */
    QIOT_MBFUNC_0X65 = 0x65, /* 自定义功能码-- 发送升级计划信息 */
    QIOT_MBFUNC_0X66 = 0x66, /* 自定义功能码-- 发送升级文件信息 */
    QIOT_MBFUNC_0X67 = 0x67, /* 自定义功能码-- 发送升级文件 */
    QIOT_MBFUNC_0X68 = 0x68, /* 自定义功能码-- 发送更新结果 */
};

enum
{
    QIOT_MBBYTEORDER_BIG = 0,
    QIOT_MBBYTEORDER_LITTLE = 1,
    QIOT_MBBYTEORDER_BIGSWAP = 2,
    QIOT_MBBYTEORDER_LITTLESWAP = 3,
};

enum
{
    QIOT_MB_MODELTYPE_BOOL = 0, /* 布尔值事件 */
    QIOT_MB_MODELTYPE_NUM = 1,  /* 数值事件   */
    QIOT_MB_MODELTYPE_BYTE = 2, /* 字节流事件 */
    QIOT_MB_MODELTYPE_ENUM = 3, /* 枚举值事件 */
};

typedef struct
{
    Quos_twll_t head;
    quint16_t addr; /* 起始地址 */
    quint16_t bit;  /* bit地址 */
    quint16_t len;  /* 占用长度 */
    uint16_t tslId; /* 物模型ID */
    void *tslNode;  /* 物模型节点*/
    uint8_t func;   /* 功能码 */
    Quos_dpDataType_e dpType;
    quint16_t modelId;
} writeNode_T;

typedef struct
{
    quint16_t eventId;
    union
    {
        qbool vBool;
        struct
        {
            double min;
            double max;
        } vNum;
        struct
        {
            qint64_t *value;
            quint16_t num;
        } vEnum;
        struct
        {
            quint8_t *val;
            quint16_t len;
        } vByte;
    } value;
} ql_MBEvent_t;

typedef struct
{
    quint16_t modelId;
    quint8_t modelType;
    quint8_t dataType;
    quint8_t len;
    quint8_t byte_order;
    double increment;
    double multiple;
    ql_MBEvent_t *event;
} ql_MBTsl_t;

/* 串口 */
typedef enum
{
    QTH_MBUART_PARITY_NONE = 0,
    QTH_MBUART_PARITY_EVEN = 1,
    QTH_MBUART_PARITY_ODD = 2,
    QTH_MBUART_PARITY_MARK = 3,
    QTH_MBUART_PARITY_SPACE = 4,
} QIot_MBParity_e;
/* uart data bits */
typedef enum
{
    QTH_MBUART_DATABITS_5 = 0,
    QTH_MBUART_DATABITS_6 = 1,
    QTH_MBUART_DATABITS_7 = 2,
    QTH_MBUART_DATABITS_8 = 3,
} QIot_MBDataBits_e;
/* uart stop bits */
typedef enum
{
    QTH_MBUART_STOPBITS_1 = 0,
    QTH_MBUART_STOPBITS_1_5 = 1,
    QTH_MBUART_STOPBITS_2 = 2,
} QIot_MBStopBits_e;

typedef struct
{
    quint16_t port;
    quint32_t baudrate;
    QIot_MBDataBits_e dataBits;
    QIot_MBParity_e parity;
    QIot_MBStopBits_e stopBits;
} QIot_MBPortCfg_t;

typedef struct
{
    QIot_MBPortCfg_t cfg;
    quint32_t cmdInterval;
    quint32_t pollingInterval;
    void *pollTimer;
    quint8_t resendCount;
    quint32_t cmdCount;
    qbool pollFirst;
} ql_MBUart_t;

/* 子设备 */
#define QIOT_MBSUB_DK_MAXSIZE 32
typedef struct
{
    char subDk[QIOT_MBSUB_DK_MAXSIZE + 1];
    char subDs[QTH_DS_MAXSIZE + 1];
    qbool online;
    quint8_t timeoutCnt; /* 超时未收到数据次数 */
} ql_MBSubDevInfo_t;

typedef struct
{
    char subPk[QTH_PK_MAXSIZE + 1];
    char subPs[QTH_PS_MAXSIZE + 1];
} ql_MBSubProductInfo_t;

/* 设备 */
typedef struct
{
    quint16_t port;
    quint16_t addr;
    ql_MBSubDevInfo_t *subDev;
} ql_MBSlave_t;

typedef struct
{
    quint8_t bitOffset;
    quint8_t byteOffset;
    quint16_t tslId;
    quint16_t modelId;
} ql_MBRegData_t;

typedef struct
{
    quint8_t *buff;
    quint8_t buffLen;
    qbool flag;
    ql_MBSubDevInfo_t *subDev;
} ql_MBCacheData_t;

typedef struct
{
    quint16_t regAddr;
    quint8_t regNum;
    ql_MBRegData_t *regData;
    quint8_t regDataNum;
    ql_MBCacheData_t *cache;
    quint8_t cacheNum;
} ql_MBFunc_t;

typedef struct
{
    ql_MBSubProductInfo_t *subProduct;
    ql_MBSlave_t *slave;
    quint8_t slaveNum;
    ql_MBFunc_t *func0x01;
    quint8_t func0x01Num;
    ql_MBFunc_t *func0x02;
    quint8_t func0x02Num;
    ql_MBFunc_t *func0x03;
    quint8_t func0x03Num;
    ql_MBFunc_t *func0x04;
    quint8_t func0x04Num;
    ql_MBFunc_t *func0x05;
    quint8_t func0x05Num;
    ql_MBFunc_t *func0x06;
    quint8_t func0x06Num;
    ql_MBFunc_t *func0x0f;
    quint8_t func0x0fNum;
    ql_MBFunc_t *func0x10;
    quint8_t func0x10Num;
} ql_MBDev_t;

/* modbus配置信息 */

/**************************************************************************
 * @brief This callback function is called when Modbus components need to send data to serial port. The serial port sending ability should be implemented in this callback function.
 * @param [in] port Serial port ID
 * @param [in] buf Data to be sent.
 * @param bufLen Length of the data to be sent
 * @retval True:Successful execution; False: Failed execution
 ***************************************************************************/
typedef qbool (*QIot_MBSend_f)(quint16_t port, const quint8_t *buf, quint32_t bufLen);
/**************************************************************************
 * @brief After Modbus components are initialized, the device information contained in the configuration file will be inputted in the callback function. You should implement the operations of serial port sending and receiving and connection between the device and Developer Center
 * @param [in] pk ProductKey generated when you create the product in Developer Center.
 * @param [in] ps ProductSecret generated when you create the product in Developer Center.
 * @param [in] portInfo Serial port configurations in the configuration file
 * @param [in] portNum Number of serial ports in the configuration file.
 ***************************************************************************/
typedef void (*QIot_MBInitCb_f)(char *pk, char *ps, QIot_MBPortCfg_t *portInfo[], quint32_t portNum);

typedef struct
{
    char productKey[QTH_PK_MAXSIZE + 1];
    char productSecret[QTH_PS_MAXSIZE + 1];
    qbool reportAll;
    quint8_t devType;
    quint32_t version;
    quint32_t otaInvt; /* OTA轮询 */
    ql_MBTsl_t *model;
    quint32_t modelNum;
    ql_MBUart_t *uart;
    quint32_t uartNum;
    ql_MBDev_t *dev;
    quint32_t devNum;
    QIot_MBSend_f sendFunc;
    QIot_MBInitCb_f initCb;
} Ql_MBConfigInfo_t;

/* 子设备上下线事件 */
typedef struct
{
    quint16_t port;
    quint8_t slaveAddr;
    qbool onlineFlag;
} Ql_MBSubDevEvent_t;

extern Ql_MBConfigInfo_t cfgInfo;

quint16_t Ql_iotMDDevCRC16(const quint8_t *data, quint32_t len);
qbool Ql_iotMDDevSetUartPoll(qbool enable);
void Ql_iotMDDevChannelAdd(quint16_t port, Quos_socketRecvNotifyCb_f recvDataFunc, quint32_t sendInterVal);
void Ql_iotMDDevChannelDel(void);
qbool Ql_iotMBDevTtlvSend(const void *ttlvHead, quint16_t port, quint16_t addr);
quint32_t Ql_iotMDDevGetUartCmdNum(quint16_t port);
/**************************************************************************
 * @brief 开启或者关闭单个串口轮询
 * @param []
 * @retval
 ***************************************************************************/
qbool Ql_iotMBDevSetSignelUartPoll(quint8_t uartIdx, qbool enable);
/**************************************************************************
 * @brief Initializes Modbus components.
 * @param [in] portList List of serial ports used to burn configuration file
 * @param [in] portNum Number of serial ports used to burn configuration file.
 * @param [in] sendFunc Callback function of sending data to the serial port.
 * @param [in] initCb Initialization callback function
 * @retval True:Successful execution; False: Failed execution
 ***************************************************************************/
qbool Ql_iotMBInit(quint16_t portList[], quint32_t portNum, QIot_MBSend_f sendFunc, QIot_MBInitCb_f initCb);
/**************************************************************************
 * @brief Transfers the format of the TSL data issued by Developer Center to Modbus format and sends the data to Modbus sub-device.
 * @param [in] ttlvHead TTLV data table
 * @retval True:Successful execution; False: Failed execution
 ***************************************************************************/
qbool Ql_iotMBCloudRecv(const void *ttlvHead);
/**************************************************************************
 * @brief Forwards Modbus data received by the serial port to Modbus components and processes the Modbus data.
 * @param [in] port Serial port ID.
 * @param [in] data Modbus data received by the serial port
 * @param [in] len Length of Modbus data received by the serial port
 * @retval True:Successful execution; False: Failed execution
 ***************************************************************************/
qbool Ql_iotMBLocalRecv(quint16_t port, quint8_t *data, quint32_t len);
/**************************************************************************
 * @brief Send the specified modbus command to the serial port and wait for a reply
 * @param [in] port Serial port ID.
 * @param [in] data Modbus data to be sent from the serial port
 * @param [in] len Length of Modbus data to be sent from the serial port
 * @param [in] recvCB recv callback
 * @param [in] priority priority send
 * @retval True:Successful execution; False: Failed execution
 ***************************************************************************/
qbool Ql_iotMBLocalSend(quint16_t port, quint8_t *data, quint32_t len, Quos_socketRecvNodeCb_f recvCB, qbool priority);
/**************************************************************************
 * @brief De-initializes Modbus components
 * @retval True:Successful execution; False: Failed execution
 ***************************************************************************/
qbool Ql_iotMBDeinit(void);
#endif/*CONFIG_CLOUD_ENABLE_MODBUS */
#endif/*__QTH_MB_DEV_H__ */
