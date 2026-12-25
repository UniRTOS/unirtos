/*************************************************************************
** @author : larry.chen
** @version : 0.0.1
** @date : 2023.03.03
** @brief : the define of error code for DMP level, range: -0x1000 ~ -0x3fff
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QTH_ERRORCODE_H__
#define __QTH_ERRORCODE_H__

#include "quos_errorCode.h"


/****************************************************************************
            the error code marco define for module LQTH_CONFIG
****************************************************************************/
#define OPRT_QTH_CONFIG_READ_FAILED                               (-0x1000)  //-4096, 读配置失败
#define OPRT_QTH_CONFIG_WRITE_FAILED                              (-0x1001)  //-4097, 写配置失败
#define OPRT_QTH_CONFIG_SET_DEVINFO_FAILED                        (-0x1002)  //-4098, 设置设备信息失败
#define OPRT_QTH_CONFIG_APPVER_STRDUMP_FAILED                     (-0x1003)  //-4099, 设置APP Version失败
#define OPRT_QTH_CONFIG_FORMT_ERROR                               (-0x1004)  //-4100, 设置数据格式错误
#define OPRT_QTH_CONFIG_MAC_GET_FAILED                            (-0x1005)  //-4101, 设备MAC获取失败


/****************************************************************************
            the error code marco define for module LQTH_DEV
****************************************************************************/
#define OPRT_QTH_DEV_GET_CONFIG_FAILED                            (-0x1100)  //-4352, 获取配置失败
#define OPRT_QTH_DEV_NOT_AUTH                                     (-0x1101)  //-4353, 设备未认证
#define OPRT_QTH_DEV_CONN_FAILED                                  (-0x1102)  //-4354, 设备连接失败
#define OPRT_QTH_DEV_RESET_FAILED                                 (-0x1103)  //-4355, 设备重置失败
#define OPRT_QTH_DEV_REMOVE_FAILED                                (-0x1104)  //-4356, 设备移除失败
#define OPRT_QTH_DEV_ALREADY_CONNECTED                            (-0x1105)  //-4357, 设备已连接
#define OPRT_QTH_DEV_RESET_ABNORMAL                               (-0x1106)  //-4358, 设备重置异常(一机一密设备收到了新的设备密钥)
#define OPRT_QTH_DEV_STOP_CONNECTED                               (-0x1107)  //-4359, 设备未发起连接

/****************************************************************************
            the error code marco define for module LQTH_CMD
****************************************************************************/
#define OPRT_QTH_CMD_PKG_FORMAT_INVALID                           (-0x1200)  //-4608, 数据包格式错误
#define OPRT_QTH_CMD_PKG_GENERATE_FAILED                          (-0x1201)  //-4609, 数据包生成失败
#define OPRT_QTH_CMD_UNSUPPORTED                                  (-0x1202)  //-4610, 数据命令不支持
#define OPRT_QTH_CMD_PKG_SEND_FAILED                              (-0x1203)  //-4611, 数据包发送失败
#define OPRT_QTH_CMD_PKG_LEN_FAILED                              (-0x1204)  //-4611, 数据包长度不足

/****************************************************************************
            the error code marco define for module LQTH_WAN
****************************************************************************/
#define OPRT_QTH_WAN_PKG_FORMAT_INVALID                           (-0x1300)  //-4864, 广域网数据包格式错误
#define OPRT_QTH_WAN_PKG_REPEATED                                 (-0x1301)  //-4865, 广域网数据包重复
#define OPRT_QTH_WAN_GET_TOPIC_FAILED                             (-0x1302)  //-4866, 广域网获取 topic 失败
#define OPRT_QTH_WAN_UNKNOWN_FAILED                               (-0x1303)  //-4867, 广域网未知连接错误


/****************************************************************************
            the error code marco define for module LQTH_LAN
****************************************************************************/
#define OPRT_QTH_LAN_UDP_INIT_FAILED                              (-0x1400)  //-5120, UDP初始化失败
#define OPRT_QTH_LAN_TCP_INIT_FAILED                              (-0x1401)  //-5121, TCP初始化失败
#define OPRT_QTH_LAN_GET_TCP_RANDOM_FAILED                        (-0x1402)  //-5122, 获取 TCP 链路 random 失败


/****************************************************************************
            the error code marco define for module LQTH_LOC
****************************************************************************/
#define OPRT_QTH_LOC_OUTSIDE_IS_NULL                              (-0x1500)  //-5376, 外置定位数据为空


/****************************************************************************
            the error code marco define for module QTH_SEND
****************************************************************************/
#define OPRT_QTH_SEND_INSERT_FAILED                               (-0x1600)  //-5632, 插入发送链表失败
#define OPRT_QTH_SEND_SOCKET_FAILED                               (-0x1601)  //-5633, SOCKET发送数据失败
#define OPRT_QTH_SEND_ACK_FAILED                                  (-0x1602)  //-5634, 等待发送ACK失败
#define OPRT_QTH_SEND_LINK_FAILED                                 (-0x1603)  //-5635, 没有可用的发送链路
#define OPRT_QTH_SEND_WAN_FAILED                                  (-0x1604)  //-5636, 广域网连接异常
#define OPRT_QTH_SEND_PHYMODEL_FAILED                             (-0x1605)  //-5637, 发送 PHYMODEL 数据失败
#define OPRT_QTH_SEND_TRANS_FAILED                                (-0x1606)  //-5638, 发送 TRANS 数据失败
#define OPRT_QTH_SEND_LOCATION_FAILED                             (-0x1607)  //-5639, 发送 LOCATION 数据失败
#define OPRT_QTH_SEND_NTP_FAILED                                  (-0x1608)  //-5640, 发送 NTP 数据失败


/****************************************************************************
            the error code marco define for module QTH_DMP(IOT平台下发的异常)
****************************************************************************/
#define OPRT_QTH_DMP_SERVER_ERROR                               (-0x1700)  //-5888, 调用其他微服务接口网络错误
#define OPRT_QTH_DMP_SEND_NOT_ALLOW                             (-0x1701)  //-5889, 设备消息被限制
#define OPRT_QTH_DMP_AUTH_NOT_ALLOW                             (-0x1702)  //-5890, 设备不能激活
#define OPRT_QTH_DMP_AUTH_ALREADY                               (-0x1703)  //-5891, 设备已认证
#define OPRT_QTH_DMP_PK_NOT_FOUND                               (-0x1704)  //-5892, 通过PK没有查到产品信息
#define OPRT_QTH_DMP_PAYLOAD_INVALID                            (-0x1705)  //-5893, 密码解析错误
#define OPRT_QTH_DMP_SIGN_ERROR                                 (-0x1706)  //-5894, Sign错误
#define OPRT_QTH_DMP_RAND_ILLEGAL                               (-0x1707)  //-5895, Rand不符合规则
#define OPRT_QTH_DMP_MISMATCH                                   (-0x1708)  //-5896, 参数传入的DK,PK与数据库存储的DK,PK不一致
#define OPRT_QTH_DMP_DK_ILLEGAL                                 (-0x1709)  //-5897, DK不符合规则
#define OPRT_QTH_DMP_FLAG_ILLEGAL                               (-0x170a)  //-5898, Flag不符合规则
#define OPRT_QTH_DMP_CLIENTID_ERROR                             (-0x170b)  //-5899, ClientId规则和Password不匹配
#define OPRT_QTH_DMP_DS_ERROR                                   (-0x170c)  //-5900, 设备的DS错误
#define OPRT_QTH_DMP_DK_NOT_FOUND                               (-0x170d)  //-5901, 没查到设备信息
#define OPRT_QTH_DMP_SUB_RELATED                                (-0x170e)  //-5902, 网关与子设备没有关联关系
#define OPRT_QTH_DMP_SUB_CONNECT_ALREADY                        (-0x170f)  //-5903, 子设备重复登录
#define OPRT_QTH_DMP_DEV_OFFLINE                                (-0x1710)  //-5904, 设备不在线
#define OPRT_QTH_DMP_UNKNOWN_ERROR                              (-0x1711)  //-5905, 未知错误
#define OPRT_QTH_DMP_DEV_STATIC                                 (-0x1712)  //-5906, 静态设备不可认证
#define OPRT_QTH_DMP_SERVER_CHANGE                              (-0x1713)  //-5907, 断线重连
#define OPRT_QTH_DMP_DISCONNECT                                 (-0x1714)  //-5908, 主动断开连接
#define OPRT_QTH_DMP_RESET                                      (-0x1715)  //-5909, 云端重置
#define OPRT_QTH_DMP_NET_SWITCH                                 (-0x1716)  //-5910, 网络切换
/****************************************************************************
            the error code marco define for module LQTH_BIND
****************************************************************************/
#define OPRT_QTH_BIND_START_TIMER_FAILED                          (-0x1800)  //-6144, 开启binding信息上报定时器失败


/****************************************************************************
            the error code marco define for module LQTH_LOC
****************************************************************************/
#define OPRT_QTH_LOC_GET_INSIDE_FAILED                            (-0x1900)  //-6400, 获取内置定位数据失败


/****************************************************************************
            the error code marco define for module LQTH_OTA
****************************************************************************/
#define OPRT_QTH_OTA_REQUEST_FAILED                               (-0x1a00)  //-6656, 发起OTA请求失败
#define OPRT_QTH_OTA_ID_NOT_TASK                                  (-0x1a01)  //-6657, 该组件标识没有在进行的OTA任务
#define OPRT_QTH_OTA_DEV_OFFLINE                                  (-0x1a02)  //-6658, 设备离线状态无法更新OTA状态
#define OPRT_QTH_OTA_BUSY                                         (-0x1a03)  //-6659, 已经处于OTA任务重


/****************************************************************************
            the error code marco define for module LQTH_BLE
****************************************************************************/
#define OPRT_QTH_BLE_CREATE_DB_FAILED                             (-0x1b00)  //-6912, 创建 ble db 失败
#define OPRT_QTH_BLE_ADD_SOCKET_CHANNEL_FAILED                    (-0x1b01)  //-6913, 添加 ble socket channel 失败
#define OPRT_QTH_BLE_APP_CONFIG_TIMEOUT                           (-0x1b02)  //-6914, 等待APP配网超时
#define OPRT_QTH_BLE_ALREADY_CONNECT                              (-0x1b03)  //-6915, ble 已连接
#define OPRT_QTH_BLE_GET_INDEX_FAILED                             (-0x1b04)  //-6916, 获取ble索引失败

/****************************************************************************
            the error code marco define for module LQTH_WIFI
****************************************************************************/
#define OPRT_QTH_WIFI_OPEN_NETCFG_FAILED                          (-0x1c00)  //-7168, 打开 wifi 配网失败
#define OPRT_QTH_WIFI_CONN_ROUTER_FAILED                          (-0x1c01)  //-7169, 连接路由器失败
#define OPRT_QTH_WIFI_ROUTER_DISCONNECTED                         (-0x1c02)  //-7170, 路由器断连
#define OPRT_QTH_WIFI_ROUTER_SSID_NOTFOUND                        (-0x1c03)  //-7171, 路由器SSID为空
#define OPRT_QTH_WIFI_ROUTER_NOT_CONNECT                          (-0x1c04)  //-7172, 当前未连接路由器
#define OPRT_QTH_WIFI_CONN_INTERNET_FAILED                        (-0x1c05)  //-7173, 无法连接因特网
#define OPRT_QTH_WIFI_SWITCH_FAILED                               (-0x1c06)  //-7174, 切换路由器失败

/****************************************************************************
            the error code marco define for module LQTH_SUBDEV
****************************************************************************/
#define OPRT_QTH_SUBDEV_OFFLINE                                   (-0x1d00)  //-7424, 当前子设备离线
#define OPRT_QTH_SUBDEV_NODE_NOTFOUND                             (-0x1d01)  //-7425, 未找到当前子设备
#define OPRT_QTH_SUBDEV_PS_NOTFOUNT                               (-0x1d02)  //-7426, 未找到当前子设备产品密钥
#define OPRT_QTH_SUBDEV_DS_NOTFOUNT                               (-0x1d03)  //-7427, 未找到当前子设备设备密钥
#define OPRT_QTH_SUBDEV_ALREADY_LOGIN                             (-0x1d04)  //-7428, 当前子设备已登陆

/****************************************************************************
            the error code marco define for module LQTH_SUBMGR
****************************************************************************/
#define OPRT_QTH_SUBMGR_OPEN_NETCFG_FAILED                    (-0x1e00)  //-7680, 

/****************************************************************************
            the error code marco define for module LQTH_SUBOTA
****************************************************************************/
#define OPRT_QTH_SUBOTA_ISBUSY                    (-0x1f00)  //-7936, 正处于OTA进程中

#endif /* __QTH_ERRORCODE_H__ */
