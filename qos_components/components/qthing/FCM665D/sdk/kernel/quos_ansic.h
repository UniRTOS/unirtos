/*************************************************************************
 * @version : 0.0.1
 * @date : 2023.05.18
 * @brief : the implements of ansic
 * @copyright : Copyright 2022-2023 Quectel Inc. All Rights Reserved.
 *************************************************************************/
#ifndef __QUOS_ANSIC_H__
#define __QUOS_ANSIC_H__
#include "qhal_types.h"
#include "qhal_sdk_config.h"

#ifdef __cplusplus
extern "C"
{
#endif

	/**
	 * Calculates the power of a base number raised to an exponent.
	 *
	 * This function computes the power of a base number raised to an exponent without using the standard library's pow function.
	 * It handles both positive and negative exponents by using a loop for multiplication and division for negative exponents.
	 *
	 * @param base The base number.
	 * @param exp The exponent.
	 * @return The result of base raised to the power of exp.
	 */
	double Quos_pow(double base, double exp);

	/**
	 * Rounds a floating-point number to the nearest integer.
	 *
	 * This function aims to round a double-precision floating-point number to the nearest integer using the "round half away from zero" strategy.
	 * This means that if the number is exactly halfway between two integers, it will be rounded to the integer with the greater absolute value.
	 *
	 * @param value The double-precision floating-point number to be rounded.
	 * @return The rounded integer value, returned as a qint64_t type.
	 */
	qint64_t Quos_round(double value);

	/**
	 * Calculates the absolute value of a double-precision floating-point number.
	 * This function achieves the purpose of obtaining the absolute value by manipulating the binary representation of the floating-point number.
	 *
	 * @param value The double-precision floating-point number for which to calculate the absolute value.
	 * @return Returns the absolute value of the input floating-point number.
	 *
	 * Note: This function does not change the original floating-point number, but returns its absolute value.
	 *       It directly manipulates the binary representation of the floating-point number to achieve the goal, which is different from the conventional method of comparing and operating.
	 */
	double Quos_fabs(double value);

	/**
	 * Calculates the sine of a given angle using a Taylor series approximation.
	 *
	 * @param x The angle in radians for which to calculate the sine.
	 * @return The sine value of the given angle.
	 *
	 * This function approximates the sine value by using a Taylor series expansion.
	 * The series is evaluated term by term, with each term being added to the result until
	 * the specified precision is achieved. The precision control condition is when the absolute
	 * value of the term is less than 0.0000001, which is the condition to stop the series approximation.
	 */
	double Quos_sin(double x);

	/**
	 * Calculates the cosine of a given angle using the Taylor series approximation.
	 *
	 * @param x The angle in radians for which to calculate the cosine.
	 * @return The approximate cosine value of the given angle.
	 *
	 * This function approximates the cosine of an angle using the Taylor series expansion.
	 * It starts with an initial term of 1.0 and iteratively adds terms of the series until
	 * the absolute value of the term is less than 0.0000001, ensuring the precision of the approximation.
	 * The series alternates and decreases in magnitude, with each term being calculated based on the previous one.
	 */
	double Quos_cos(double x);

	/**
	 * Calculates the square root of a given number using the Newton-Raphson method.
	 *
	 * @param a The number to find the square root of. If a is negative, the function returns 0.0.
	 * @return The square root of the given number.
	 */
	double Quos_sqrt(double a);

	/**
	 * Calculates the inverse tangent of a given value x using the Taylor series expansion.
	 * This function approximates the value of arctan(x) through a series summation, suitable for calculating atan values within a specific precision.
	 *
	 * @param x The value for which to calculate the inverse tangent.
	 * @return The approximate value of the inverse tangent of x.
	 */
	double Quos_atan(double x);

	/**
	 * Calculates the angle of the point (x, y) relative to the positive direction of the x-axis.
	 * This function is used to calculate the phase angle of a point in a rectangular coordinate system,
	 * that is, the angle between the line from the origin to the point and the positive direction of the x-axis.
	 *
	 * @param y The y-coordinate of the point.
	 * @param x The x-coordinate of the point.
	 * @return Returns the phase angle of the point, with units in radians.
	 *
	 * Note: This function does not directly use the standard library's atan2 function, but instead implements similar functionality through custom logic.
	 * The main difference from the standard atan2 is that this function does not handle special cases (such as x=0, y=0) in the same way.
	 */
	double Quos_atan2(double y, double x);

	/**
	 * Duplicates a string into a new dynamically allocated buffer.
	 *
	 * This function takes a string as input and returns a new string that is a duplicate of the input.
	 * The new string is allocated using QUOS_CALLOC, and the memory must be manually freed after use to avoid memory leaks.
	 *
	 * @param str The string to duplicate. It should not be NULL.
	 * @return A pointer to the newly allocated string that contains a copy of the input string.
	 *         If memory allocation fails, NULL is returned.
	 */
	char *Quos_strdup(const void *str);

	/**
	 * Quos_strchr function: Searches for the first occurrence of a character in a string.
	 *
	 * The purpose of this function is to find the first occurrence of a specified character in a given string.
	 * If the character is found, it returns a pointer to the position where the character is found in the string.
	 * If the character is not found or the input string is NULL, it returns NULL.
	 *
	 * @param s  The string to be searched, which is a pointer to a constant character array.
	 * @param c  The character to find, not an integer, to match the function's internal implementation.
	 * @return   Returns a pointer to the first occurrence of the character in the string,
	 *           or NULL if the character is not found or the input string is NULL.
	 */
	char *Quos_strchr(const char *s, char c);

	/**
	 * Quos_strcpy function: Copies the string pointed to by src, including the terminating null character, to the buffer pointed to by dst.
	 *
	 * @param dst Pointer to the destination buffer where the content is to be copied.
	 * @param src Pointer to the source string to be copied.
	 *
	 * @return Returns a pointer to the destination string dst.
	 *
	 * Note: This function does not check for sufficient space in the destination buffer, which may lead to buffer overflow.
	 */
	char *Quos_strcpy(char *dst, const char *src);

	/**
	 * @brief : Copy characters from string
	 * @param [in] dst: Destination string
	 * @param [in] src: Source string
	 * @param [in] maxlen: Number of characters to be copied
	 * @return : Pointer to the destination string
	 * @note: none
	 */
	char *Quos_strncpy(char *dst, const char *src, qint32_t maxlen);

	/**
	 * @brief : Compare two strings
	 * @param [in] str1: First string
	 * @param [in] str2: Second string
	 * @return : 0 if the strings are equal. A value greater than 0 if the first character that does not match has a greater value in str1 than in str2. A value less than 0 if the first character that does not match has a lesser value in str1 than in str2
	 * @note: none
	 */
	qint32_t Quos_strcmp(const char *str1, const char *str2);

	/**
	 * @brief : Compare two strings
	 * @param [in] str1: First string
	 * @param [in] str2: Second string
	 * @param [in] maxlen: Number of characters to be compared
	 * @return : 0 if the strings are equal. A value greater than 0 if the first character that does not match has a greater value in str1 than in str2. A value less than 0 if the first character that does not match has a lesser value in str1 than in str2
	 * @note: none
	 */
	qint32_t Quos_strncmp(const char *str1, const char *str2, quint32_t maxlen);

	/**
	 * @brief : Compare two strings ignoring case
	 * @param [in] str1: First string
	 * @param [in] str2: Second string
	 * @param [in] maxlen: Number of characters to be compared
	 * @return : 0 if the strings are equal. A value greater than 0 if the first character that does not match has a greater value in str1 than in str2. A value less than 0 if the first character that does not match has a lesser value in str1 than in str2
	 * @note: none
	 */
	qint32_t Quos_strncasecmp(const char *str1, const char *str2, qint32_t maxlen);

	/**
	 * @brief : Get string length
	 * @param [in] str: String to be measured
	 * @return : Length of the string
	 * @note: none
	 */
	quint32_t Quos_strlen(const char *str);

	/**
	 * @brief : Locate substring
	 * @param [in] str1: String to be searched
	 * @param [in] str2: Substring to be located
	 * @return : Pointer to the first occurrence of the substring in the string. NULL if the substring is not found
	 * @note: none
	 */
	char *Quos_strstr(const char *str1, const char *str2);

	/**
	 * @brief : Convert string to unsigned long integer
	 * @param [in] cp: String to be converted
	 * @param [out] endp: Pointer to the first invalid character
	 * @param [in] base: Number base to be used (between 2 and 36)
	 * @return : Converted unsigned long integer value
	 * @note: none
	 */
	quint64_t Quos_strtoul(const char *cp, char **endp, quint32_t base);

	/**
	 * @brief : Convert string to long integer
	 * @param [in] cp: String to be converted
	 * @param [out] endp: Pointer to the first invalid character
	 * @param [in] base: Number base to be used (between 2 and 36)
	 * @return : Converted long integer value
	 * @note: none
	 */
	qint64_t Quos_strtol(const char *cp, char **endp, quint32_t base);

	/**
	 * @brief : Convert string to double
	 * @param [in] nptr: String to be converted
	 * @param [out] endptr: Pointer to the first invalid character
	 * @return : Converted double value
	 * @note: none
	 */
	double Quos_strtod(const char *nptr, char **endptr);

	/**
	 * @brief : Convert string to integer
	 * @param [in] nptr: String to be converted
	 * @return : Converted integer value
	 * @note: none
	 */
	qint32_t Quos_atoi(const char *nptr);

	/**
	 * @brief : Convert integer to string
	 * @param [in] number: Integer to be converted
	 * @param [out] string: Pointer to the destination string
	 * @return : Pointer to the destination string
	 * @note: none
	 */
	qbool Quos_itoa(qint64_t number, char *string);
	/**
	 * @brief : Fill a block of memory with a specified value
	 * @param [in] str: Pointer to the memory block to be filled
	 * @param [in] c: Value to be set. The value is passed as an int, but the function fills the block of memory using the unsigned char conversion of this value.
	 * @param [in] n: Number of bytes to be set to the value
	 * @return : Pointer to the memory block str
	 * @note: none
	 */
	void *Quos_memset(void *str, qint32_t c, quint32_t n);

	/**
	 * @brief : Compare two blocks of memory
	 * @param [in] str1: Pointer to the first block of memory to compare
	 * @param [in] str2: Pointer to the second block of memory to compare
	 * @param [in] n: Number of bytes to compare
	 * @return : An integer less than, equal to, or greater than zero if the first n bytes of str1 are found, respectively, to be less than, to match, or be greater than the first n bytes of str2.
	 * @note: none
	 */
	qint32_t Quos_memcmp(const void *str1, const void *str2, quint32_t n);
	/**
	 * @brief : Copy a block of memory from src to dst
	 * @param [in] dst: Pointer to the destination block of memory
	 * @param [in] src: Pointer to the source of data to be copied
	 * @param [in] count: Number of bytes to copy
	 * @return : Pointer to the destination block of memory
	 * @note: The memory areas dst and src should not overlap. Use Quos_memmove() if the memory areas do overlap.
	 */
	void *Quos_memmove(void *dst, const void *src, quint32_t count);

#ifdef __cplusplus
}
#endif

#endif /* __QUOS_ANSIC_H__ */