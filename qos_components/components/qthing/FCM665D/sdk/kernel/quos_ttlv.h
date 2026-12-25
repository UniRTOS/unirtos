/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : the implements of ttlv
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/

#ifndef __QUOS_TTLV_H__
#define __QUOS_TTLV_H__

#include "quos_cjson.h"
#include "qhal_sdk_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

	typedef enum
	{
		QUOS_DPDATA_TYPE_BOOL = 0,
		QUOS_DPDATA_TYPE_INT,
		QUOS_DPDATA_TYPE_FLOAT,
		QUOS_DPDATA_TYPE_TEXT,
		QUOS_DPDATA_TYPE_STRUCT,
		QUOS_DPDATA_TYPE_RAW,
	} Quos_dpDataType_e;

	/**
	 * @brief : releases data table resources
	 * @param [in] ttlvHead: data table
	 * @return : void
	 * @note: none
	 */
	void Quos_ttlvFree(void **ttlvHead);

	/**
	 * @brief : gets the number of nodes in the data table
	 * @param [in] ttlvHead: data table
	 * @return : the number of nodes in the data table
	 * @note: none
	 */
	quint32_t Quos_ttlvGetCount(const void *ttlvHead);

	/**
	 * @brief : extracts data nodes from the data table
	 * @param [in] ttlvHead: data table
	 * @param [in] index: data node index
	 * @param [out] id: data node ID
	 * @param [out] type: data node type
	 * @return : data node point
	 * @note: the return value does not need to be released after being used
	 */
	void *Quos_ttlvGetNode(const void *ttlvHead, quint16_t index, quint16_t *id, Quos_dpDataType_e *type);

	/**
	 * @brief : gets data node type
	 * @param [in] ttlvNode: data node
	 * @param [out] type: data node type
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvGetNodeType(const void *ttlvNode, Quos_dpDataType_e *type);

	/**
	 * @brief : gets the node data in bool type
	 * @param [in] ttlvNode: data node
	 * @param [out] value: node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvGetNodeBool(const void *ttlvNode, qbool *value);

	/**
	 * @brief : gets the node data in integer type
	 * @param [in] ttlvNode: data node
	 * @param [out] value: node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvGetNodeInt(const void *ttlvNode, qint64_t *value);

	/**
	 * @brief : gets the node data in float type
	 * @param [in] ttlvNode: data node
	 * @param [out] value: node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvGetNodeFloat(const void *ttlvNode, double *value);

	/**
	 * @brief : Gets the node data in string type.
	 * @param [in] ttlvNode: data node
	 * @return :
	 * @note: The return value does not need to be released after being used
	 */
	char *Quos_ttlvGetNodeString(const void *ttlvNode);

	/**
	 * @brief : gets the node data in text type
	 * @param [in] ttlvNode: data node
	 * @param [out] value: node data
	 * @return : Null: Failed execution; Others: Node data
	 * @note: the return value does not need to be released after being used
	 */
	quint32_t Quos_ttlvGetNodeByte(const void *ttlvNode, quint8_t **value);
	quint32_t Quos_ttlvGetNodeText(const void *ttlvNode, char **value);

	/**
	 * @brief : gets the node data in struct type
	 * @param [in] ttlvNode: data node
	 * @return : pointer of the data table
	 * @note: the return value does not need to be released after being used
	 */
	void *Quos_ttlvGetNodeStruct(const void *ttlvNode);

	/**
	 * @brief : gets the node data in raw type
	 * @param [in] ttlvNode: data node
	 * @param [out] value: node data
	 * @return : 0: Failed execution; >0: Length of node data actually read
	 * @note: the return value does not need to be released after being used
	 */
	quint32_t Quos_ttlvGetNodeRaw(const void *ttlvNode, quint8_t **value);

	/**
	 * @brief : gets the type of data for the specified ID node
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [out] type: data data type
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvGetIdType(const void *ttlvHead, quint16_t id, Quos_dpDataType_e *type);

	/**
	 * @brief : gets the specified ID node data in bool type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [out] value: node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvGetIdBool(const void *ttlvHead, quint16_t id, qbool *value);

	/**
	 * @brief : gets the specified ID node data in integer type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [out] value: node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvGetIdInt(const void *ttlvHead, quint16_t id, qint64_t *value);

	/**
	 * @brief : gets the specified ID node data in float type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [out] value: node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvGetIdFloat(const void *ttlvHead, quint16_t id, double *value);

	/**
	 * @brief : Gets the specified ID node data in string type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @return :
	 * @note: the return value does not need to be released after being used
	 */

	char *Quos_ttlvGetIdString(const void *ttlvHead, quint16_t id);

	/**
	 * @brief : gets the specified ID node data in text type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [out] value: node data
	 * @return : null: Failed execution; Others: Node data
	 * @note: the return value does not need to be released after being used
	 */
	quint32_t Quos_ttlvGetIdText(const void *ttlvHead, quint16_t id, char **value);
	quint32_t Quos_ttlvGetIdByte(const void *ttlvHead, quint16_t id, quint8_t **value);

	/**
	 * @brief : gets the specified ID node data in struct type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @return : pointer of the data table
	 * @note: the return value does not need to be released after being used
	 */
	void *Quos_ttlvGetIdStruct(const void *ttlvHead, quint16_t id);

	/**
	 * @brief : gets the specified ID node data in raw type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [out] value: node data
	 * @return : 0: Failed execution; >0: Length of node data actually read
	 * @note: the return value does not need to be released after being used
	 */
	quint32_t Quos_ttlvGetIdRaw(const void *ttlvHead, quint16_t id, quint8_t **value);

	/**
	 * @brief : adds the node data in bool type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [in] value: node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvAddIdBool(void **ttlvHead, quint16_t id, qbool value);

	/**
	 * @brief : adds the node data in integer type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [in] num: node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvAddIdInt(void **ttlvHead, quint16_t id, qint64_t num);

	/**
	 * @brief : adds the node data in float type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [in] num: node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvAddIdFloat(void **ttlvHead, quint16_t id, double num);

	/**
	 * @brief : adds a node in float type to the TTLV linked list, you need to specify how many decimal places to keep
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [in] value: node data
	 * @param [in] precision: node data precision
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvAddIdFloatEx(void **ttlvHead, quint16_t id, double value, quint8_t precision);

	/**
	 * @brief : Adds the node data in string type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [in] data: node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvAddIdString(void **ttlvHead, quint16_t id, const char *data);

	/**
	 * @brief : adds the node data in text type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [in] data: node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvAddIdText(void **ttlvHead, quint16_t id, const char *data, quint32_t len);
	qbool Quos_ttlvAddIdByte(void **ttlvHead, quint16_t id, const quint8_t *data, quint32_t len);

	/**
	 * @brief : adds the node data in raw type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [in] data: node data
	 * @param [in] len: length of node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvAddIdRaw(void **ttlvHead, quint16_t id, const quint8_t *data, quint32_t len);

	/**
	 * @brief : adds the node data in struct type
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @param [in] vStruct: node data
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvAddIdStruct(void **ttlvHead, quint16_t id, void *vStruct);

	/**
	 * @brief : delete the specified ID node
	 * @param [in] ttlvHead: data table
	 * @param [in] id: data node ID
	 * @return : void
	 * @note: none
	 */
	void Quos_ttlvRemove(void **ttlvHead, quint16_t id);

	/**
	 * @brief : Determines whether the TTLV list is an array struct
	 * @param [in] ttlvHead: data table
	 * @param [out] isArray: True is array; False is struct
	 * @return : True:Successful execution; False: Failed execution
	 * @note: none
	 */
	qbool Quos_ttlvIsStructArray(const void *ttlvHead, qbool *isArray);

	/**
	 * @brief : convert byte stream to ttlv
	 * @param [in] buffer: byte stream
	 * @param [in] len: byte stream len
	 * @return : pointer of the data table
	 * @note: none
	 */
	void *Quos_ttlvUnformat(const quint8_t *buffer, quint32_t len);

	/**
	 * @brief : convert ttlv to byte stream
	 * @param [in] ttlvHead: data table
	 * @param [out] retBuf: byte stream
	 * @return : byte stream len
	 * @note: none
	 */
	quint32_t Quos_ttlvFormat(const void *ttlvHead, quint8_t *retBuf);

	/**
	 * @brief : get byte stream len
	 * @param [in] ttlvHead: data table
	 * @return : byte stream
	 * @note: none
	 */
	quint32_t Quos_ttlvFormatLen(const void *ttlvHead);

	/**
	 * @brief Copies a TTLV (Type-Tag-Length-Value) structure.
	 *
	 * This function iterates through the input TTLV linked list and creates a new TTLV linked list
	 * based on the type and value of each node. Supported types include boolean, integer, float,
	 * text, raw data, and nested structures. If an error occurs during the copying process,
	 * the function will release the allocated memory and return NULL.
	 *
	 * @param ttlvHead Pointer to the head node of the TTLV linked list to be copied.
	 * @return Pointer to the head node of the newly created TTLV linked list. Returns NULL if copying fails.
	 */
	void *Quos_ttlvCopy(const void *ttlvHead);

	/**
	 * @brief : print ttlv data
	 * @param [in] ttlvHead: data table
	 * @return : void
	 * @note: none
	 */
	void Quos_ttlvHeadPrintf(const void *ttlvHead);

	/**
	 * @brief : convert json to ttlv
	 * @param [in] json: json data
	 * @return : pointer of the data table
	 * @note: none
	 */
	void *Quos_json2Ttlv(const Quos_cjson_t *json);

	/**
	 * @brief : convert ttlv to json
	 * @param [in] ttlvHead: data table
	 * @return : pointer of the data json
	 * @note: none
	 */
	Quos_cjson_t *Quos_ttlv2Json(const void *ttlvHead);

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_TTLV_H__ */
