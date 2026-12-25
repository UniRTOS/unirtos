/*************************************************************************
** @author : niko.huang
** @version : 0.0.1
** @date : 2023.03.03
** @brief : the implements of http client
** @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
*************************************************************************/

#ifndef __QUOS_HTTP_H__
#define __QUOS_HTTP_H__
#include "quos_config.h"

#if (1 == CONFIG_KERNEL_ENABLE_HTTP)
#ifdef __cplusplus
extern "C"
{
#endif

#include "quos_connect.h"

enum
{
    QUOS_HTTP_CODE_ERR_DATA = -255,
    QUOS_HTTP_CODE_ERR_RAM,
    QUOS_HTTP_CODE_ERR_NET,
};

typedef struct
{
    char *rawHeaders;
    char *payload;
    quint16_t payloadLen;
} Quos_httpReqData_t;

typedef qbool (*Quos_httpFileWriteCb_f)(const char *filename, quint32_t offset, quint8_t *writeBuf, quint32_t writeLen);
typedef qbool (*Quos_httpFileReadCb_f)(const char *filename, quint32_t offset, quint8_t *readBuf, quint32_t readLen);

typedef struct
{
    Quos_httpFileWriteCb_f writeCb;
    Quos_httpFileReadCb_f readCb;
    char *filename;
    quint32_t size;
    quint32_t offset;
    qbool isPostForm;
} Quos_httpReqFile_t;

typedef qbool (*Quos_httpEventCb_f)(qint32_t httpCode, const char *retHeader, const quint8_t *recvBuf, quint32_t recvLen);

/**
** @brief : Create http request
** @param [in] httpFd: http handle
** @param [in] opt: http option
** @param [in] url: http url
** @param [in] eventCB: event callback
** @param [in] reqData: request send date
** @param [in] reqFile: request send file
** @param [in] pdpcid: pdp context ID
** @return : TRUE on success. Others on error
** @note : none
**/
qbool Quos_httpRequest(void **httpFd, const char *opt, const char *url, Quos_connectSslKey_t *sslKey,Quos_httpEventCb_f eventCB, const Quos_httpReqData_t *reqData, const Quos_httpReqFile_t *reqFile, quint8_t pdpcid);
/**
** @brief : Download files over http
** @param [in] httpFd: http handle
** @param [in] url: http url
** @param [in] eventCB: event callback
** @param [in] reqData: request send date
** @param [in] filename: file path
** @param [in] offset: file offset
** @param [in] pdpcid: pdp context ID
** @return : TRUE on success. Others on error
** @note : none
**/
qbool Quos_httpGetDownload(void **httpFd, const char *url, Quos_httpEventCb_f eventCB, const Quos_httpReqData_t *reqData, const char *filename, Quos_httpFileWriteCb_f fileWriteCb, quint32_t offset, quint8_t pdpcid);
/**
** @brief : Upload files through http
** @param [in] httpFd: http handle
** @param [in] url: http url
** @param [in] eventCB: event callback
** @param [in] reqData: request send date
** @param [in] filename: file path
** @param [in] fileSize: file size
** @param [in] pdpcid: pdp context ID
** @return : TRUE on success. Others on error
** @note : none
**/
qbool Quos_httpPostForm(void **httpFd, const char *url, Quos_httpEventCb_f eventCB, const Quos_httpReqData_t *reqData, const char *filename, Quos_httpFileReadCb_f fileReadCb, quint32_t fileSize, quint8_t pdpcid);
/**
** @brief : Obtain the file download or upload progress
** @param [in] httpFd: http handle
** @param [out] bodyLen: Length of file download or upload
** @param [out] bodyType: http body type
** @param [out] retHeader: http header
** @return : TRUE on success. Others on error
** @note : none
**/
qbool Quos_httpFileRate(const void *httpFd, quint32_t *bodyLen, qint32_t *bodyType, char **retHeader);
/**
** @brief : An http get request is initiated
** @param [in] URL: http request url
** @param [in] EVENTCB: http callback
** @param [in] REQDATA: http request data
** @param [in] PDPCID: pdp context ID
** @return : TRUE on success. Others on error
** @note : none
**/
#define Quos_httpGet(URL, SSLKEY, EVENTCB, REQDATA, PDPCID) Quos_httpRequest(NULL, "GET", URL, SSLKEY, EVENTCB, REQDATA, NULL, PDPCID)
/**
** @brief : An http post request is initiated
** @param [in] URL: http request url
** @param [in] EVENTCB: http callback
** @param [in] REQDATA: http request data
** @param [in] PDPCID: pdp context ID
** @return : TRUE on success. Others on error
** @note : none
**/
#define Quos_httpPost(URL, SSLKEY, EVENTCB, REQDATA, PDPCID) Quos_httpRequest(NULL, "POST", URL, SSLKEY, EVENTCB, REQDATA, NULL, PDPCID)
/**
** @brief : An http put request is initiated
** @param [in] URL: http request url
** @param [in] EVENTCB: http callback
** @param [in] REQDATA: http request data
** @param [in] PDPCID: pdp context ID
** @return : TRUE on success. Others on error
** @note : none
**/
#define Quos_httpPut(URL, SSLKEY, EVENTCB, REQDATA, PDPCID) Quos_httpRequest(NULL, "PUT", URL, SSLKEY, EVENTCB, REQDATA, NULL, PDPCID)
/**
** @brief : An http delete request is initiated
** @param [in] URL: http request url
** @param [in] EVENTCB: http callback
** @param [in] REQDATA: http request data
** @param [in] PDPCID: pdp context ID
** @return : TRUE on success. Others on error
** @note : none
**/
#define Quos_httpDelete(URL, SSLKEY, EVENTCB, REQDATA, PDPCID) Quos_httpRequest(NULL, "DELETE", URL, SSLKEY, EVENTCB, REQDATA, NULL, PDPCID)

#ifdef __cplusplus
}
#endif

#endif /* CONFIG_KERNEL_ENABLE_HTTP */
#endif /* __QUOS_HTTP_H__ */
