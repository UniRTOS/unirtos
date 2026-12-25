/*************************************************************************
  * @version : 0.0.1
  * @date : 2023.03.03
  * @brief : the define of error code for kernel level, range: -0x4000 ~ -0x7fff
  * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QUOS_ERRORCODE_H__
#define __QUOS_ERRORCODE_H__
#include "qhal_errorCode.h"
/****************************************************************************
            the error code marco define for module QUOS_AES
****************************************************************************/
#define OPRT_AES_INIT_CONTEXT_FAILED                        (-0x4000)  /* AES contex 初始化失败 */
#define OPRT_AES_INIT_CONTEXT_IV_FAILED                     (-0x4001)  /* AES contex iv 初始化失败 */


/****************************************************************************
            the error code marco define for module QUOS_EVENT
****************************************************************************/
#define OPRT_EVENT_INIT_FAILED                              (-0x4100)  /* event 组件初始化失败 */
#define OPRT_EVENT_REG_CALLBACK_FAILED                      (-0x4101)  /* event 注册 callback 失败 */
#define OPRT_EVENT_POST_FAILED                              (-0x4102)  /* event 发布事件失败 */


/****************************************************************************
            the error code marco define for module QUOS_SWTIMER
****************************************************************************/
#define OPRT_SWTIMER_INIT_FAILED                            (-0x4200)  /* swTimer 组件初始化失败 */
#define OPRT_SWTIMER_START_FAILED                           (-0x4201)  /* swTimer 添加失败 */
#define OPRT_SWTIMER_DELETE_FAILED                          (-0x4202)  /* swTimer 删除失败 */


/****************************************************************************
            the error code marco define for module QUOS_TIME
****************************************************************************/
#define OPRT_TIME_INIT_FAILED                               (-0x4300)  /* time 组件初始化失败 */


/****************************************************************************
            the error code marco define for module QUOS_LOG
****************************************************************************/
#define OPRT_LOG_INIT_FAILED                                (-0x4400)  /* log 组件初始化失败 */
#define OPRT_LOG_INVALID_LEVEL                               (-0x4401)  /* log 无效级别 */

/****************************************************************************
            the error code marco define for module QUOS_SOCKET
****************************************************************************/
#define OPRT_SOCKET_INIT_FAILED                             (-0x4500)  /* socket 组件初始化失败 */
#define OPRT_SOCKET_ADDCHL_FAILED                           (-0x4501)  /* socket 添加通道失败 */

/****************************************************************************
            the error code marco define for module QUOS_MQTT
****************************************************************************/
#define OPRT_MQTT_INSIDE_FAILED                             (-0x4600)  //-17920, mqtt 内部错误
#define OPRT_MQTT_NET_FAILED                                (-0x4601)  //-17921, mqtt 网络异常
#define OPRT_MQTT_PING_FAILED                               (-0x4602)  //-17922, mqtt 心跳异常
#define OPRT_MQTT_SUBSCRI_FAILED                            (-0x4603)  //-17923, mqtt 订阅错误
#define OPRT_MQTT_CONNECT_FAILED                            (-0x4604)  //-17924, mqtt 连接错误
#define OPRT_MQTT_UNNACCEPTABLE_PROTOCOL                    (-0x4605)  //-17925, mqtt 不支持的协议版本
#define OPRT_MQTT_CLIENTID_REJECTED                         (-0x4606)  //-17926, mqtt 标识符被拒绝
#define OPRT_MQTT_SERVER_UNAVAILABLE                        (-0x4607)  //-17927, mqtt 服务器不可用
#define OPRT_MQTT_BAD_USERNAME_OR_PASSWORD                  (-0x4608)  //-17928, mqtt 用户名或密码错误
#define OPRT_MQTT_NOT_AUTHORIZED                            (-0x4609)  //-17929, mqtt 未授权
#define OPRT_MQTT_URL_ANALYZE_FAILED                        (-0x460a)  //-17930, URL解析失败
#define OPRT_MQTT_GET_IP_FAILED                             (-0x460b)  //-17931, 获取IP地址失败
#define OPRT_MQTT_DATA_PACKAGE_FAILED                       (-0x460c)  //-17932, 数据包构建失败
#define OPRT_MQTT_DATA_SEND_FAILED                          (-0x460d)  //-17933, 数据包发送失败
#define OPRT_MQTT_DATA_HEAD_INVALID                         (-0x460e)  /* MQTT数据包头无效 */
#define OPRT_MQTT_DATA_LEN_INVALID                          (-0x460f)  /* MQTT数据包长度无效 */
#define OPRT_MQTT_CHLFD_INVALID                             (-0x4610)  /* MQTT通道句柄无效 */
#define OPRT_MQTT_CONNECT_TIMEOUT                           (-0x4611)  /* mqtt 连接超时 */
#define OPRT_MQTT_SEND_LIST_FULL                            (-0x4612)  /* mqtt 发送队列已满 */
#define OPRT_MQTT_SEND_TIMEOUT                              (-0x4613)  /* mqtt 发送错误 */
#define OPRT_MQTT_PING_TIMEOUT                              (-0x4614)  /* mqtt 心跳超时 */
#define OPRT_MQTT_TOPIC_OVERFLOW                            (-0x4615)  /* mqtt 主题溢出 */
/****************************************************************************
            the error code marco define for module QUOS_WORKQ
****************************************************************************/
#define OPRT_WORKQ_INIT_FAILED                              (-0x4700)  /* 工作队列初始化失败 */
#define OPRT_WORKQ_FULL_FAILED                              (-0x4701)  /* 工作队列已满 */

/****************************************************************************
            the error code marco define for module QUOS_TOOLS
****************************************************************************/
#define OPRT_URL_ANALYZE_FAILED                             (-0x4800)  /* URL解析失败 */

/****************************************************************************
            the error code marco define for module QUOS_DATASTORE
****************************************************************************/
#define OPRT_DATASTORE_INVALID_CTX                          (-0x4900)  /* datastore 无效的context */
#define OPRT_DATASTORE_INVALID_HEAD                         (-0x4901)  /* datastore 无效的head */
#define OPRT_DATASTORE_WRITE_FAILED                         (-0x4902)  /* datastore 写入失败 */
#define OPRT_DATASTORE_READ_FAILED                          (-0x4903)  /* datastore 读取失败 */
#define OPRT_DATASTORE_INVALID_CRC                          (-0x4904)  /* datastore 校验失败 */
#define OPRT_DATASTORE_INVALID_MASK                         (-0x4905)  /* datastore 无效的mask */

/****************************************************************************
 *            the error code marco define for module QUOS_IPCACHE
****************************************************************************/
#define OPRT_IPCACHE_HOSTNAME_NOTFOUND                      (-0x4a00)  /* ipcache 找不到hostname */
#define OPRT_IPCACHE_DEFAULT_NOTFOUND                       (-0x4a01)  /* ipcache 找不到默认地址 */
#define OPRT_IPCACHE_IP_NOTFOUND                            (-0x4a02)  /* ipcache 找不到ip地址 */
/****************************************************************************
            the error code marco define for module QUOS_HTTP
****************************************************************************/
#define OPRT_HTTP_CHLFD_INVALID                             (-0x4b00)  /* http通道句柄无效 */
#define OPRT_HTTP_ISBUSY                                    (-0x4b01)  /* http通道正在使用中 */
#define OPRT_HTTP_REQUEST_TIMEOUT                           (-0x4b02)  /* http请求超时 */
#define OPRT_HTTP_HEADER_CB_RETURN_FALSE                    (-0x4b03)  /* http header回调函数返回false */
#define OPRT_HTTP_HEADER_LENGTH_INVALID                     (-0x4b04)  /* http header长度无效 */
#define OPRT_HTTP_NET_FAILED                                (-0x4b05)  /* http网络错误 */
#define OPRT_HTTP_MEMORY_FAILED                             (-0x4b06)  /* http内存分配失败 */
#define OPRT_HTTP_PARAM_INVALID                             (-0x4b07)  /* http参数错误 */
#define OPRT_HTTP_FILE_READ_FAILED                          (-0x4b08)  /* http文件读取失败 */
#define OPRT_HTTP_FILE_WRITE_FAILED                         (-0x4b09)  /* http文件写入失败 */
#define OPRT_HTTP_SOCKET_FAILED                             (-0x4b0a)  /* http网络套接字错误 */
#define OPRT_HTTP_CONNECT_FAILED                            (-0x4b0b)  /* http连接失败 */
#define OPRT_HTTP_SSL_FAILED                                (-0x4b0c)  /* http SSL错误 */
#define OPRT_HTTP_PARSE_FAILED                              (-0x4b0d)  /* http解析错误 */
#define OPRT_HTTP_PROTOCOL_FAILED                           (-0x4b0e)  /* http协议错误 */
#define OPRT_HTTP_UNKNOWN_ERROR                             (-0x4b0f)  /* http未知错误 */

/****************************************************************************
            the error code marco define for module QUOS_TXMGR
****************************************************************************/
#define OPRT_TXMGR_CHLFD_INVALID                            (-0x4c00)  /* txdata通道句柄无效 */
#define OPRT_TXMGR_LABEL_NOTFOUND                           (-0x4c01)  /* txdata标签不存在 */

/****************************************************************************
            the error code marco define for module QUOS_COAP
****************************************************************************/
#define OPRT_COAP_INIT_FAILED                               (-0x4d00)  /* CoAP连接初始化失败 */
#define OPRT_COAP_DEINIT_FAILED                             (-0x4d01)  /* CoAP连接去初始化失败 */
#define OPRT_COAP_MESSAGE_FORMAT_FAILED                     (-0x4d02)  /* CoAP消息序列化失败 */
#define OPRT_COAP_MESSAGE_PARSE_FAILED                      (-0x4d03)  /* CoAP消息反序列化失败 */
#define OPRT_COAP_OPTION_SET_FAILED                         (-0x4d04)  /* CoAP选项设置失败 */
#define OPRT_COAP_OPTION_NOT_FOUND                          (-0x4d05)  /* CoAP选项未找到 */
#define OPRT_COAP_PAYLOAD_SIZE_EXCEEDED                     (-0x4d06)  /* CoAP载荷大小超限 */
#define OPRT_COAP_URL_PATH_INVALID                          (-0x4d07)  /* CoAP URL路径格式无效 */
#define OPRT_COAP_PARAM_INVALID                             (-0x4d08)  /* CoAP函数参数无效 */
#define OPRT_COAP_SEND_FAILED                               (-0x4d09)  /* CoAP消息发送失败 */
#define OPRT_COAP_BUFFER_TOO_SMALL                          (-0x4d0a)  /* CoAP缓冲区长度不足 */
#define OPRT_COAP_MSG_CLONE_FAILED                          (-0x4d0b)  /* CoAP消息克隆失败 */
#define OPRT_COAP_SOCKET_TX_FAILED                          (-0x4d0c)  /* CoAP套接字发送失败 */

#endif /* __QUOS_ERRORCODE_H__ */
