/*
  Copyright (c) 2009-2017 Dave Gamble and  Quos_cjson_t contributors

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files (the "Software"), to deal
  in the Software without restriction, including without limitation the rights
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:

  The above copyright notice and this permission notice shall be included in
  all copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
  THE SOFTWARE.
*/

#ifndef __QUOS_CJSON_H__
#define __QUOS_CJSON_H__
#include "qhal_types.h"
#include "qhal_sdk_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

#ifndef CONFIG_KERNEL_ENABLE_JSON
#define CONFIG_KERNEL_ENABLE_JSON 0
#endif

#if (1 == CONFIG_KERNEL_ENABLE_JSON)
#define Quos_cjson_t cJSON
#define Quos_cjsonVersion cJSON_Version
#define Quos_cjsonParse cJSON_Parse
#define Quos_cjsonParseWithLength cJSON_ParseWithLength
#define Quos_cjsonParseWithOpts cJSON_ParseWithOpts
#define Quos_cjsonParseWithLengthOpts cJSON_ParseWithLengthOpts
#define Quos_cjsonPrint cJSON_Print
#define Quos_cjsonPrintUnformatted cJSON_PrintUnformatted
#define Quos_cjsonPrintBuffered cJSON_PrintBuffered
#define Quos_cjsonPrintPreallocated cJSON_PrintPreallocated
#define Quos_cjsonDelete cJSON_Delete

#define Quos_cjsonGetArraySize cJSON_GetArraySize
#define Quos_cjsonGetArrayItem cJSON_GetArrayItem
#define Quos_cjsonGetObjectItem cJSON_GetObjectItem
#define Quos_cjsonGetObjectItemCaseSensitive cJSON_GetObjectItemCaseSensitive
#define Quos_cjsonHasObjectItem cJSON_HasObjectItem
#define Quos_cjsonGetErrorPtr cJSON_GetErrorPtr
#define Quos_cjsonGetStringValue cJSON_GetStringValue
#define Quos_cjsonGetNumberValue cJSON_GetNumberValue

#define Quos_cjsonIsInvalid cJSON_IsInvalid
#define Quos_cjsonIsFalse cJSON_IsFalse
#define Quos_cjsonIsTrue cJSON_IsTrue
#define Quos_cjsonIsBool cJSON_IsBool
#define Quos_cjsonIsNull cJSON_IsNull
#define Quos_cjsonIsNumber cJSON_IsNumber
#define Quos_cjsonIsString cJSON_IsString
#define Quos_cjsonIsArray cJSON_IsArray
#define Quos_cjsonIsObject cJSON_IsObject
#define Quos_cjsonIsRaw cJSON_IsRaw

#define Quos_cjsonCreateNull cJSON_CreateNull
#define Quos_cjsonCreateTrue cJSON_CreateTrue
#define Quos_cjsonCreateFalse cJSON_CreateFalse
#define Quos_cjsonCreateBool cJSON_CreateBool
#define Quos_cjsonCreateNumber cJSON_CreateNumber
#define Quos_cjsonCreateString cJSON_CreateString
#define Quos_cjsonCreateRaw cJSON_CreateRaw
#define Quos_cjsonCreateArray cJSON_CreateArray
#define Quos_cjsonCreateObject cJSON_CreateObject
#define Quos_cjsonCreateStringReference cJSON_CreateStringReference
#define Quos_cjsonCreateObjectReference cJSON_CreateObjectReference
#define Quos_cjsonCreateArrayReference cJSON_CreateArrayReference
#define Quos_cjsonCreateIntArray cJSON_CreateIntArray
#define Quos_cjsonCreateFloatArray cJSON_CreateFloatArray
#define Quos_cjsonCreateDoubleArray cJSON_CreateDoubleArray
#define Quos_cjsonCreateStringArray cJSON_CreateStringArray
#define Quos_cjsonAddItemToArray cJSON_AddItemToArray
#define Quos_cjsonAddItemToObject cJSON_AddItemToObject
#define Quos_cjsonAddItemToObjectCS cJSON_AddItemToObjectCS
#define Quos_cjsonAddItemReferenceToArray cJSON_AddItemReferenceToArray
#define Quos_cjsonAddItemReferenceToObject cJSON_AddItemReferenceToObject
#define Quos_cjsonDetachItemViaPointer cJSON_DetachItemViaPointer
#define Quos_cjsonDetachItemFromArray cJSON_DetachItemFromArray
#define Quos_cjsonDeleteItemFromArray cJSON_DeleteItemFromArray
#define Quos_cjsonDetachItemFromObject cJSON_DetachItemFromObject
#define Quos_cjsonDetachItemFromObjectCaseSensitive cJSON_DetachItemFromObjectCaseSensitive
#define Quos_cjsonDeleteItemFromObject cJSON_DeleteItemFromObject
#define Quos_cjsonDeleteItemFromObjectCaseSensitive cJSON_DeleteItemFromObjectCaseSensitive
#define Quos_cjsonInsertItemInArray cJSON_InsertItemInArray
#define Quos_cjsonReplaceItemViaPointer cJSON_ReplaceItemViaPointer
#define Quos_cjsonReplaceItemInArray cJSON_ReplaceItemInArray
#define Quos_cjsonReplaceItemInObject cJSON_ReplaceItemInObject
#define Quos_cjsonReplaceItemInObjectCaseSensitive cJSON_ReplaceItemInObjectCaseSensitive
#define Quos_cjsonDuplicate cJSON_Duplicate
#define Quos_cjsonCompare cJSON_Compare
#define Quos_cjsonMinify cJSON_Minify

#define Quos_cjsonAddNullToObject cJSON_AddNullToObject
#define Quos_cjsonAddTrueToObject cJSON_AddTrueToObject
#define Quos_cjsonAddFalseToObject cJSON_AddFalseToObject
#define Quos_cjsonAddBoolToObject cJSON_AddBoolToObject
#define Quos_cjsonAddNumberToObject cJSON_AddNumberToObject
#define Quos_cjsonAddStringToObject cJSON_AddStringToObject
#define Quos_cjsonAddRawToObject cJSON_AddRawToObject
#define Quos_cjsonAddObjectToObject cJSON_AddObjectToObject
#define Quos_cjsonAddArrayToObject cJSON_AddArrayToObject

#define Quos_cjsonSetIntValue cJSON_SetIntValue
#define Quos_cjsonSetNumberHelper cJSON_SetNumberHelper
#define Quos_cjsonSetNumberHelper cJSON_SetNumberHelper
#define Quos_cjsonSetValuestring cJSON_SetValuestring
#define Quos_cjsonArrayForEach cJSON_ArrayForEach
#else
/* The  Quos_cjson_t structure: */
typedef struct Quos_cjson_t
{
	/* next/prev allow you to walk array/object chains. Alternatively, use GetArraySize/GetArrayItem/GetObjectItem */
	struct Quos_cjson_t *next;
	struct Quos_cjson_t *prev;
	/* An array or object item will have a child pointer pointing to a chain of the items in the array/object. */
	struct Quos_cjson_t *child;

	/* The type of the item, as above. */
	int type;

	/* The item's string, if type==QUOS_cJSON_String  and type == QUOS_cJSON_Raw */
	char *valuestring;
	/* writing to valueint is DEPRECATED, use Quos_cjsonSetNumberValue instead */
	int valueint;
	/* The item's number, if type==QUOS_cJSON_Number */
	double valuedouble;

	/* The item's name string, if this item is the child of, or is in the list of subitems of an object. */
	char *string;
} Quos_cjson_t;

/**
 * @brief : get the version of the cJSON library
 * @param : none
 * @return : the version string
 * @note : none
 */
const char *Quos_cjsonVersion(void);

/**
 * @brief : parse a JSON string
 * @param [in] : value the JSON string to parse
 * @return : the parsed JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonParse(const char *value);

/**
 * @brief : parse a JSON string with a specified buffer length
 * @param [in] : value the JSON string to parse
 * @param [in] : buffer_length the length of the buffer
 * @return : the parsed JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonParseWithLength(const char *value, quint32_t buffer_length);

/**
 * @brief : parse a JSON string with options
 * @param [in] : value the JSON string to parse
 * @param [out] : return_parse_end the end of the parsed string
 * @param [in] : require_null_terminated whether to require a null-terminated string or not
 * @return : the parsed JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonParseWithOpts(const char *value, const char **return_parse_end, qbool require_null_terminated);

/**
 * @brief : parse a JSON string with options and a specified buffer length
 * @param [in] : value the JSON string to parse
 * @param [in] : buffer_length the length of the buffer
 * @param [out] : return_parse_end the end of the parsed string
 * @param [in] : require_null_terminated whether to require a null-terminated string or not
 * @return : the parsed JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonParseWithLengthOpts(const char *value, quint32_t buffer_length, const char **return_parse_end, qbool require_null_terminated);

/**
 * @brief : print a JSON object to a string
 * @param [in] : item the JSON object to print
 * @return : the printed string
 * @note : none
 */
char *Quos_cjsonPrint(const Quos_cjson_t *item);

/**
 * @brief : print a JSON object to a string without formatting
 * @param [in] : item the JSON object to print
 * @return : the printed string
 * @note : none
 */
char *Quos_cjsonPrintUnformatted(const Quos_cjson_t *item);

/**
 * @brief : print a JSON object to a string with a preallocated buffer
 * @param [in] : item the JSON object to print
 * @param [in] : prebuffer the size of the preallocated buffer
 * @param [in] : fmt whether to format the string or not
 * @return : the printed string
 * @note : none
 */
char *Quos_cjsonPrintBuffered(const Quos_cjson_t *item, int prebuffer, qbool fmt);

/**
 * @brief : print a JSON object to a preallocated buffer
 * @param [in] : item the JSON object to print
 * @param [in] : buffer the preallocated buffer
 * @param [in] : length the length of the buffer
 * @param [in] : format whether to format the string or not
 * @return : true if the object was printed successfully, false otherwise
 * @note : none
 */
qbool Quos_cjsonPrintPreallocated(Quos_cjson_t *item, char *buffer, const int length, const qbool format);

/**
 * @brief : delete a JSON object
 * @param [in] : item the JSON object to delete
 * @return : none
 * @note : none
 */
void Quos_cjsonDelete(Quos_cjson_t *item);

/**
 * @brief : get the size of a JSON array
 * @param [in] : array the JSON array
 * @return : the size of the array
 * @note : none
 */
int Quos_cjsonGetArraySize(const Quos_cjson_t *array);

/**
 * @brief : get an item from a JSON array
 * @param [in] : array the JSON array
 * @param [in] : index the index of the item
 * @return : the item at the index
 * @note : none
 */
Quos_cjson_t *Quos_cjsonGetArrayItem(const Quos_cjson_t *array, int index);

/**
 * @brief : get an item from a JSON object
 * @param [in] : object the JSON object
 * @param [in] : string the key of the item
 * @return : the item with the key
 * @note : none
 */
Quos_cjson_t *Quos_cjsonGetObjectItem(const Quos_cjson_t *const object, const char *const string);

/**
 * @brief : get an item from a JSON object case sensitively
 * @param [in] : object the JSON object
 * @param [in] : string the key of the item
 * @return : the item with the key
 * @note : none
 */
Quos_cjson_t *Quos_cjsonGetObjectItemCaseSensitive(const Quos_cjson_t *const object, const char *const string);

/**
 * @brief : check if a JSON object has an item with a key
 * @param [in] : object the JSON object
 * @param [in] : string the key of the item
 * @return : true if the object has the item, false otherwise
 * @note : none
 */
qbool Quos_cjsonHasObjectItem(const Quos_cjson_t *object, const char *string);

/**
 * @brief : get the error pointer of the cJSON library
 * @param : none
 * @return : the error pointer
 * @note : none
 */
const char *Quos_cjsonGetErrorPtr(void);

/**
 * @brief : get the string value of a JSON object
 * @param [in] : item the JSON object
 * @return : the string value
 * @note : none
 */
char *Quos_cjsonGetStringValue(const Quos_cjson_t *const item);

/**
 * @brief : get the number value of a JSON object
 * @param [in] : item the JSON object
 * @return : the number value
 * @note : none
 */
double Quos_cjsonGetNumberValue(const Quos_cjson_t *const item);

/**
 * @brief : Check if item is invalid
 * @param [in] item: Item to check
 * @return : True if item is invalid, false otherwise
 * @note: none
 */
qbool Quos_cjsonIsInvalid(const Quos_cjson_t *const item);

/**
 * @brief : Check if item is false
 * @param [in] item: Item to check
 * @return : True if item is false, false otherwise
 * @note: none
 */
qbool Quos_cjsonIsFalse(const Quos_cjson_t *const item);

/**
 * @brief : Check if item is true
 * @param [in] item: Item to check
 * @return : True if item is true, false otherwise
 * @note: none
 */
qbool Quos_cjsonIsTrue(const Quos_cjson_t *const item);

/**
 * @brief : Check if item is boolean
 * @param [in] item: Item to check
 * @return : True if item is boolean, false otherwise
 * @note: none
 */
qbool Quos_cjsonIsBool(const Quos_cjson_t *const item);

/**
 * @brief : Check if item is null
 * @param [in] item: Item to check
 * @return : True if item is null, false otherwise
 * @note: none
 */
qbool Quos_cjsonIsNull(const Quos_cjson_t *const item);

/**
 * @brief : Check if item is number
 * @param [in] item: Item to check
 * @return : True if item is number, false otherwise
 * @note: none
 */
qbool Quos_cjsonIsNumber(const Quos_cjson_t *const item);

/**
 * @brief : Check if item is string
 * @param [in] item: Item to check
 * @return : True if item is string, false otherwise
 * @note: none
 */
qbool Quos_cjsonIsString(const Quos_cjson_t *const item);

/**
 * @brief : Check if item is array
 * @param [in] item: Item to check
 * @return : True if item is array, false otherwise
 * @note: none
 */
qbool Quos_cjsonIsArray(const Quos_cjson_t *const item);

/**
 * @brief : Check if item is object
 * @param [in] item: Item to check
 * @return : True if item is object, false otherwise
 * @note: none
 */
qbool Quos_cjsonIsObject(const Quos_cjson_t *const item);

/**
 * @brief : Check if item is raw
 * @param [in] item: Item to check
 * @return : True if item is raw, false otherwise
 * @note: none
 */
qbool Quos_cjsonIsRaw(const Quos_cjson_t *const item);

/**
 * @brief : Create a null JSON object
 * @return : Returns a null JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateNull(void);

/**
 * @brief : Create a true JSON object
 * @return : Returns a true JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateTrue(void);

/**
 * @brief : Create a false JSON object
 * @return : Returns a false JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateFalse(void);

/**
 * @brief : Create a boolean JSON object
 * @param [in] : boolean The boolean value of the JSON object
 * @return : Returns a boolean JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateBool(qbool boolean);

/**
 * @brief : Create a number JSON object
 * @param [in] : num The number value of the JSON object
 * @return : Returns a number JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateNumber(double num);

/**
 * @brief : Create a string JSON object
 * @param [in] : string The string value of the JSON object
 * @return : Returns a string JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateString(const char *string);

/**
 * @brief : Create a raw JSON object
 * @param [in] : raw The raw value of the JSON object
 * @return : Returns a raw JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateRaw(const char *raw);

/**
 * @brief : Create an array JSON object
 * @return : Returns an array JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateArray(void);

/**
 * @brief : Create an object JSON object
 * @return : Returns an object JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateObject(void);

/**
 * @brief : Create a string reference JSON object
 * @param [in] : string The string reference value of the JSON object
 * @return : Returns a string reference JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateStringReference(const char *string);

/**
 * @brief : Create an object reference JSON object
 * @param [in] : child The object reference value of the JSON object
 * @return : Returns an object reference JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateObjectReference(const Quos_cjson_t *child);

/**
 * @brief : Create an array reference JSON object
 * @param [in] : child The array reference value of the JSON object
 * @return : Returns an array reference JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateArrayReference(const Quos_cjson_t *child);

/**
 * @brief : Create an integer array JSON object
 * @param [in] : numbers The integer array value of the JSON object
 * @param [in] : count The number of elements in the integer array
 * @return : Returns an integer array JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateIntArray(const int *numbers, int count);

/**
 * @brief : Create a float array JSON object
 * @param [in] : numbers The float array value of the JSON object
 * @param [in] : count The number of elements in the float array
 * @return : Returns a float array JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateFloatArray(const float *numbers, int count);

/**
 * @brief : Create a double array JSON object
 * @param [in] : numbers The double array value of the JSON object
 * @param [in] : count The number of elements in the double array
 * @return : Returns a double array JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateDoubleArray(const double *numbers, int count);

/**
 * @brief : Create a string array JSON object
 * @param [in] : strings The string array value of the JSON object
 * @param [in] : count The number of elements in the string array
 * @return : Returns a string array JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonCreateStringArray(const char *const *strings, int count);

/**
 * @brief : Add an item to an array JSON object
 * @param [in] : array The array JSON object to add the item to
 * @param [in] : item The item JSON object to add to the array
 * @return : Returns true if the item was added successfully, false otherwise
 * @note : none
 */
qbool Quos_cjsonAddItemToArray(Quos_cjson_t *array, Quos_cjson_t *item);

/**
 * @brief : Add an item to an object JSON object
 * @param [in] : object The object JSON object to add the item to
 * @param [in] : string The string key of the item to add to the object
 * @param [in] : item The item JSON object to add to the object
 * @return : Returns true if the item was added successfully, false otherwise
 * @note : none
 */
qbool Quos_cjsonAddItemToObject(Quos_cjson_t *object, const char *string, Quos_cjson_t *item);

/**
 * @brief : Add an item to an object JSON object (case sensitive)
 * @param [in] : object The object JSON object to add the item to
 * @param [in] : string The string key of the item to add to the object
 * @param [in] : item The item JSON object to add to the object
 * @return : Returns true if the item was added successfully, false otherwise
 * @note : none
 */
qbool Quos_cjsonAddItemToObjectCS(Quos_cjson_t *object, const char *string, Quos_cjson_t *item);

/**
 * @brief : Add an item reference to an array JSON object
 * @param [in] : array The array JSON object to add the item reference to
 * @param [in] : item The item reference JSON object to add to the array
 * @return : Returns true if the item reference was added successfully, false otherwise
 * @note : none
 */
qbool Quos_cjsonAddItemReferenceToArray(Quos_cjson_t *array, Quos_cjson_t *item);

/**
 * @brief : Add an item reference to an object JSON object
 * @param [in] : object The object JSON object to add the item reference to
 * @param [in] : string The string key of the item reference to add to the object
 * @param [in] : item The item reference JSON object to add to the object
 * @return : Returns true if the item reference was added successfully, false otherwise
 * @note : none
 */
qbool Quos_cjsonAddItemReferenceToObject(Quos_cjson_t *object, const char *string, Quos_cjson_t *item);

/**
 * @brief : Detach an item from a parent JSON object via pointer
 * @param [in] : parent The parent JSON object to detach the item from
 * @param [in] : item The item JSON object to detach from the parent
 * @return : Returns the detached item JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonDetachItemViaPointer(Quos_cjson_t *parent, Quos_cjson_t *const item);

/**
 * @brief : Detach an item from an array JSON object
 * @param [in] : array The array JSON object to detach the item from
 * @param [in] : which The index of the item to detach from the array
 * @return : Returns the detached item JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonDetachItemFromArray(Quos_cjson_t *array, int which);

/**
 * @brief : Delete an item from an array JSON object
 * @param [in] : array The array JSON object to delete the item from
 * @param [in] : which The index of the item to delete from the array
 * @return : none
 * @note : none
 */
void Quos_cjsonDeleteItemFromArray(Quos_cjson_t *array, int which);

/**
 * @brief : detach an item from an object JSON object
 * @param [in] : object the object JSON object to detach the item from
 * @param [in] : string the string key of the item to detach from the object
 * @return : the detached item JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonDetachItemFromObject(Quos_cjson_t *object, const char *string);

/**
 * @brief : detach an item from an object JSON object (case sensitive)
 * @param [in] : object the object JSON object to detach the item from
 * @param [in] : string the string key of the item to detach from the object
 * @return : the detached item JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonDetachItemFromObjectCaseSensitive(Quos_cjson_t *object, const char *string);

/**
 * @brief : delete an item from an object JSON object
 * @param [in] : object the object JSON object to delete the item from
 * @param [in] : string the string key of the item to delete from the object
 * @return : none
 * @note : none
 */
void Quos_cjsonDeleteItemFromObject(Quos_cjson_t *object, const char *string);

/**
 * @brief : delete an item from an object JSON object (case sensitive)
 * @param [in] : object the object JSON object to delete the item from
 * @param [in] : string the string key of the item to delete from the object
 * @return : none
 * @note : none
 */
void Quos_cjsonDeleteItemFromObjectCaseSensitive(Quos_cjson_t *object, const char *string);

/**
 * @brief : insert an item into an array JSON object
 * @param [in] : array the array JSON object to insert the item into
 * @param [in] : which the index of the item to insert into the array
 * @param [in] : newitem the item JSON object to insert into the array
 * @return : true if the item was inserted successfully, false otherwise
 * @note : none
 */
qbool Quos_cjsonInsertItemInArray(Quos_cjson_t *array, int which, Quos_cjson_t *newitem);

/**
 * @brief : replace an item in a JSON object via a pointer
 * @param [in] : parent the parent JSON object of the item to replace
 * @param [in] : item the item JSON object to replace
 * @param [in] : replacement the replacement JSON object
 * @return : true if the item was replaced successfully, false otherwise
 * @note : none
 */
qbool Quos_cjsonReplaceItemViaPointer(Quos_cjson_t *const parent, Quos_cjson_t *const item, Quos_cjson_t *replacement);

/**
 * @brief : replace an item in an array JSON object
 * @param [in] : array the array JSON object to replace the item in
 * @param [in] : which the index of the item to replace in the array
 * @param [in] : newitem the replacement item JSON object
 * @return : true if the item was replaced successfully, false otherwise
 * @note : none
 */
qbool Quos_cjsonReplaceItemInArray(Quos_cjson_t *array, int which, Quos_cjson_t *newitem);

/**
 * @brief : replace an item in an object JSON object
 * @param [in] : object the object JSON object to replace the item in
 * @param [in] : string the string key of the item to replace in the object
 * @param [in] : newitem the replacement item JSON object
 * @return : true if the item was replaced successfully, false otherwise
 * @note : none
 */
qbool Quos_cjsonReplaceItemInObject(Quos_cjson_t *object, const char *string, Quos_cjson_t *newitem);

/**
 * @brief : replace an item in an object JSON object (case sensitive)
 * @param [in] : object the object JSON object to replace the item in
 * @param [in] : string the string key of the item to replace in the object
 * @param [in] : newitem the replacement item JSON object
 * @return : true if the item was replaced successfully, false otherwise
 * @note : none
 */
qbool Quos_cjsonReplaceItemInObjectCaseSensitive(Quos_cjson_t *object, const char *string, Quos_cjson_t *newitem);

/**
 * @brief : duplicate a JSON object
 * @param [in] : item the JSON object to duplicate
 * @param [in] : recurse whether to duplicate recursively or not
 * @return : the duplicated JSON object
 * @note : none
 */
Quos_cjson_t *Quos_cjsonDuplicate(const Quos_cjson_t *item, qbool recurse);

/**
 * @brief : compare two JSON objects
 * @param [in] : a the first JSON object to compare
 * @param [in] : b the second JSON object to compare
 * @param [in] : case_sensitive whether to compare case sensitively or not
 * @return : true if the objects are equal, false otherwise
 * @note : none
 */
qbool Quos_cjsonCompare(const Quos_cjson_t *const a, const Quos_cjson_t *const b, const qbool case_sensitive);

/**
 * @brief : minify a JSON string
 * @param [in] : json the JSON string to minify
 * @return : none
 * @note : none
 */
void Quos_cjsonMinify(char *json);

/**
 * @brief : Add null to object
 * @param [in] object: Object to add null to
 * @param [in] name: Name of the null object
 * @return : Pointer to the null object
 * @note: none
 */
Quos_cjson_t *Quos_cjsonAddNullToObject(Quos_cjson_t *const object, const char *const name);

/**
 * @brief : Add true to object
 * @param [in] object: Object to add true to
 * @param [in] name: Name of the true object
 * @return : Pointer to the true object
 * @note: none
 */
Quos_cjson_t *Quos_cjsonAddTrueToObject(Quos_cjson_t *const object, const char *const name);

/**
 * @brief : Add false to object
 * @param [in] object: Object to add false to
 * @param [in] name: Name of the false object
 * @return : Pointer to the false object
 * @note: none
 */
Quos_cjson_t *Quos_cjsonAddFalseToObject(Quos_cjson_t *const object, const char *const name);

/**
 * @brief : Add boolean to object
 * @param [in] object: Object to add boolean to
 * @param [in] name: Name of the boolean object
 * @param [in] boolean: Boolean value to add
 * @return : Pointer to the boolean object
 * @note: none
 */
Quos_cjson_t *Quos_cjsonAddBoolToObject(Quos_cjson_t *const object, const char *const name, const qbool boolean);

/**
 * @brief : Add number to object
 * @param [in] object: Object to add number to
 * @param [in] name: Name of the number object
 * @param [in] number: Number value to add
 * @return : Pointer to the number object
 * @note: none
 */
Quos_cjson_t *Quos_cjsonAddNumberToObject(Quos_cjson_t *const object, const char *const name, const double number);

/**
 * @brief : Add string to object
 * @param [in] object: Object to add string to
 * @param [in] name: Name of the string object
 * @param [in] string: String value to add
 * @return : Pointer to the string object
 * @note: none
 */
Quos_cjson_t *Quos_cjsonAddStringToObject(Quos_cjson_t *const object, const char *const name, const char *const string);

/**
 * @brief : Add raw to object
 * @param [in] object: Object to add raw to
 * @param [in] name: Name of the raw object
 * @param [in] raw: Raw value to add
 * @return : Pointer to the raw object
 * @note: none
 */
Quos_cjson_t *Quos_cjsonAddRawToObject(Quos_cjson_t *const object, const char *const name, const char *const raw);

/**
 * @brief : Add object to object
 * @param [in] object: Object to add object to
 * @param [in] name: Name of the object object
 * @return : Pointer to the object object
 * @note: none
 */
Quos_cjson_t *Quos_cjsonAddObjectToObject(Quos_cjson_t *const object, const char *const name);

/**
 * @brief : Add array to object
 * @param [in] object: Object to add array to
 * @param [in] name: Name of the array object
 * @return : Pointer to the array object
 * @note: none
 */
Quos_cjson_t *Quos_cjsonAddArrayToObject(Quos_cjson_t *const object, const char *const name);

/**
 * @brief : set the integer value of a JSON object
 * @param [in] : object the JSON object
 * @param [in] : number the integer value
 * @return : the integer value
 * @note : none
 */
#define Quos_cjsonSetIntValue(object, number) ((object) ? (object)->valueint = (object)->valuedouble = (number) : (number))

/**
 * @brief : set the number value of a JSON object
 * @param [in] : object the JSON object
 * @param [in] : number the number value
 * @return : the number value
 * @note : none
 */
double Quos_cjsonSetNumberHelper(Quos_cjson_t *object, double number);
#define Quos_cjsonSetNumberValue(object, number) ((object != NULL) ? Quos_cjsonSetNumberHelper(object, (double)number) : (number))

/**
 * @brief : set the string value of a JSON object
 * @param [in] : object the JSON object
 * @param [in] : valuestring the string value
 * @return : the string value
 * @note : none
 */
char *Quos_cjsonSetValuestring(Quos_cjson_t *object, const char *valuestring);

/**
 * @brief : iterate over a JSON array
 * @param [in] : element the current element
 * @param [in] : array the JSON array
 * @return : none
 * @note : none
 */
#define Quos_cjsonArrayForEach(element, array) for (element = (array != NULL) ? (array)->child : NULL; element != NULL; element = element->next)
#endif

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_CJSON_H__ */
