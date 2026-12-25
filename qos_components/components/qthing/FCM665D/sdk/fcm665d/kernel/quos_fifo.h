/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.03.03
 * @brief : the implements of fifo
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/
#ifndef __QUOS_FIFO_H__
#define __QUOS_FIFO_H__
#include "qhal_types.h"
#include "qhal_sdk_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

	typedef struct
	{
		quint32_t head;
		quint32_t tail;
		quint32_t bufSize;
		quint8_t *fifoBuf;
	} Quos_fifo_t;

	/**
	 * @brief Initialize a FIFO queue
	 *
	 * This function initializes a FIFO queue by setting its head and tail pointers to 0,
	 * assigning the buffer size and pointer. This function does not handle dynamic memory allocation,
	 * the buffer needs to be allocated by the caller.
	 *
	 * @param buf Pointer to the buffer used for storing FIFO queue data, provided by the caller
	 * @param size Size of the buffer, determining the maximum amount of data the FIFO queue can hold
	 * @return Quos_fifo_t Returns a FIFO queue structure containing pointers and size information
	 */
	Quos_fifo_t Quos_fifoInit(quint8_t *buf, quint32_t size);

	/**
	 * Calculates the length of data currently used in the FIFO buffer.
	 *
	 * This function determines the amount of data in the FIFO by comparing the positions of the head and tail pointers.
	 * When the tail pointer is greater than or equal to the head pointer, it indicates that the data in the FIFO is contiguous,
	 * and the difference between the tail and head pointers directly reflects the length of the data.
	 * Conversely, if the tail pointer is less than the head pointer, it indicates that the FIFO buffer has been circled around,
	 * and the length of the data needs to be calculated by adding the length from the head pointer to the end of the buffer and the length from the beginning of the buffer to the tail pointer.
	 *
	 * @param fifo Pointer to the Quos_fifo_t type FIFO buffer structure.
	 * @return Returns the currently used length of the FIFO buffer as a quint32_t type value.
	 */
	quint32_t Quos_fifoUsedLen(Quos_fifo_t *fifo);

	/**
	 * Calculates the available space length of a circular buffer.
	 *
	 * This function calculates the available space for writing in a circular buffer by determining the positions of the head and tail pointers.
	 * It is important because it helps the user understand how much data can still be written to the buffer without overwriting existing data.
	 *
	 * @param fifo Pointer to the circular buffer structure. This structure contains the buffer's head, tail, and buffer size information.
	 * @return Returns the available space length of the circular buffer as a quint32_t type value.
	 *
	 * The calculation logic is as follows:
	 * - If the tail pointer is greater than or equal to the head pointer, it means there is still space at the end of the buffer to write,
	 *   and the space length is the buffer size minus the tail pointer position plus the head pointer position minus 1.
	 * - If the tail pointer is less than the head pointer, it means the buffer has wrapped around, and the space length is the head pointer position minus the tail pointer position minus 1.
	 */
	quint32_t Quos_fifoFreeLen(Quos_fifo_t *fifo);

	/**
	 * Clears the FIFO (First In, First Out) queue.
	 *
	 * This function resets the head pointer of the FIFO queue to the position of the tail pointer, effectively clearing all data in the queue.
	 * Note: This operation does not deallocate memory, it only resets the pointers, making the queue ready for new data.
	 *
	 * @param fifo Pointer to the FIFO queue structure. This pointer points to the FIFO queue that needs to be cleared.
	 */
	void Quos_fifoClear(Quos_fifo_t *fifo);

	/**
	 * @brief Resets the FIFO (First In First Out) queue.
	 *
	 * This function resets the FIFO queue by clearing the head, tail, and buffer size,
	 * and setting the buffer pointer to NULL. It is used to prepare the FIFO queue for
	 * reuse or release the resources it occupies.
	 *
	 * @param fifo Pointer to the FIFO queue structure. This structure contains the necessary
	 * information to manage the FIFO queue, including head position, tail position, buffer size,
	 * and pointer to the buffer.
	 */
	void Quos_fifoDelete(Quos_fifo_t *fifo);

	/**
	 * @brief Writes data into a circular FIFO buffer.
	 *
	 * This function attempts to write a specified number of bytes from a buffer into a circular FIFO buffer.
	 * It first checks the amount of free space in the FIFO to prevent overflow. If the amount of data to be written
	 * exceeds the available space, it will only write the amount of data that can fit. The function handles the
	 * circular nature of the buffer by wrapping the tail pointer around the buffer size when necessary.
	 *
	 * @param fifo Pointer to the circular FIFO buffer structure.
	 * @param buf Pointer to the data buffer to be written into the FIFO.
	 * @param len Number of bytes to write into the FIFO.
	 * @return quint32_t The number of bytes actually written into the FIFO.
	 */
	quint32_t Quos_fifoWrite(Quos_fifo_t *fifo, const void *buf, quint32_t len);

	/**
	 * @brief Checks and retrieves data at a specified offset in the FIFO buffer.
	 *
	 * This function checks whether there is data available at the specified offset
	 * in the given FIFO buffer. If data exists, it reads the data into the provided
	 * buffer. The function is designed for quick access to specific positions in the
	 * FIFO without requiring sequential reading.
	 *
	 * @param fifo Pointer to the FIFO buffer. Must not be NULL.
	 * @param buf Pointer to the buffer where the data from the FIFO will be stored. Must not be NULL.
	 * @param offset Offset relative to the head of the FIFO buffer, specifying the position of the data to access.
	 *
	 * @return qint8_t Returns 0 on success, -1 if an error occurs or if no data exists at the specified offset.
	 */
	qint8_t Quos_fifoCheckOffset(Quos_fifo_t *fifo, void *buf, quint32_t offset);

	/**
	 * Reads data from the FIFO without deleting it.
	 *
	 * This function reads a specified length of data from a circular buffer (FIFO) starting from a given offset, without removing the data from the buffer.
	 * It is primarily used for peeking at data in the FIFO to determine if the desired data exists, before deciding whether to actually read and remove it.
	 *
	 * @param fifo Pointer to the FIFO structure, which must be valid.
	 * @param buf Pointer to the buffer where the read data will be stored, which must be allocated and large enough to hold the read data.
	 * @param offset The offset in the FIFO from which to start reading.
	 * @param len The length of data to read.
	 * @return Returns the actual number of bytes read. If the return value is 0, it indicates that the read operation failed or no data was read.
	 */
	quint32_t Quos_fifoReadByte_noDel(Quos_fifo_t *fifo, void *buf, quint32_t offset, quint32_t len);

	/**
	 * @brief Reads data from a circular FIFO buffer.
	 *
	 * This function reads a specified number of bytes from a circular FIFO buffer and stores them into a buffer provided by the user.
	 * It automatically handles the wrap-around of the FIFO buffer's head pointer.
	 *
	 * @param fifo Pointer to the FIFO buffer structure. This structure contains the buffer's data, head and tail pointers, and buffer size.
	 * @param buf Pointer to the buffer where the read data will be stored. The buffer must be large enough to store the read data.
	 * @param len The number of bytes to read. The actual number of bytes read may be less than this value, depending on the available data in the FIFO buffer.
	 * @return quint32_t The actual number of bytes read. This value may be less than the requested length if the FIFO buffer does not contain enough data.
	 */
	quint32_t Quos_fifoReadByte_del(Quos_fifo_t *fifo, void *buf, quint32_t len);

	/**
	 * Deletes a specified number of bytes from the FIFO queue.
	 *
	 * This function is used to remove a specified number of bytes from the head of the FIFO queue. If the specified number of bytes to delete is 0, the function does nothing.
	 * If the number of bytes to delete is greater than or equal to the current number of bytes in the queue, the queue is cleared. Otherwise, the head pointer of the queue is moved
	 * forward by the specified number of bytes.
	 *
	 * @param fifo Pointer to the FIFO queue structure. This pointer indicates which FIFO queue to operate on.
	 * @param len The number of bytes to delete from the FIFO queue. Specifies how many bytes need to be removed from the head of the queue.
	 *
	 * Note: This function modifies the state of the FIFO queue, specifically changing the position of the head pointer to reflect the deletion of data.
	 */
	void Quos_fifoDeleteNByte(Quos_fifo_t *fifo, quint32_t len);

	/**
	 * @brief Searches for a substring within a circular buffer.
	 *
	 * This function attempts to find a substring within a circular buffer managed by a FIFO structure. It starts searching
	 * from a specified offset. The circular buffer is a fixed-size buffer that overwrites old data with new data when full,
	 * without requiring any elements to be deleted. This function is useful for efficiently searching for data in such buffers.
	 *
	 * @param fifo Pointer to the FIFO structure managing the circular buffer.
	 * @param offset The starting position in the buffer from which to begin the search.
	 * @param buf Pointer to the substring to search for.
	 * @param bufLen Length of the substring.
	 * @return qint32_t If the substring is found, returns the starting position of the substring in the buffer; otherwise, returns -1.
	 */
	qint32_t Quos_fifoStrstr(Quos_fifo_t *fifo, quint32_t offset, const void *buf, quint32_t bufLen);

#ifdef __cplusplus
}
#endif
#endif /* __QUOS_FIFO_H__ */
