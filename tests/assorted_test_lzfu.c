/*
 * LZFu (un)compression testing program
 *
 * Copyright (C) 2008-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <memory.h>
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "assorted_test_libcerror.h"
#include "assorted_test_libcnotify.h"
#include "assorted_test_macros.h"
#include "assorted_test_memory.h"
#include "assorted_test_unused.h"

#include "../src/assorted_lzfu.h"

/* Define to make assorted_test_lzfu generate verbose output
#define ASSORTED_TEST_LZFU_VERBOSE
 */

uint8_t assorted_test_lzfu_compressed_data[ 16 ] = {
	0x78, 0xda, 0xbd, 0x59, 0x6d, 0x8f, 0xdb, 0xb8, 0x11, 0xfe, 0x7c, 0xfa, 0x15, 0xc4, 0x7e, 0xb9 };

#if defined( __GNUC__ )

/* Tests the assorted_lzfu_get_uncompressed_data_size function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzfu_get_uncompressed_data_size(
     void )
{
	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

	/* Test regular cases
	 */
/* TODO add representative test data
	result = assorted_lzfu_get_uncompressed_data_size(
	          assorted_test_lzfu_compressed_data,
	          16,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 18 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
*/

	/* Test error cases
	 */
	result = assorted_lzfu_get_uncompressed_data_size(
	          NULL,
	          16,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = assorted_lzfu_get_uncompressed_data_size(
	          assorted_test_lzfu_compressed_data,
	          (size_t) SSIZE_MAX + 1,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = assorted_lzfu_get_uncompressed_data_size(
	          assorted_test_lzfu_compressed_data,
	          16,
	          NULL,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the assorted_lzfu_decompress function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzfu_decompress(
     void )
{
	uint8_t uncompressed_data[ 16 ];

	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

	/* Test regular cases
	 */
/* TODO add representative test data
	uncompressed_data_size = 16;

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_compressed_data,
	          16,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 18 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
*/

	/* Test error cases
	 */
	uncompressed_data_size = 16;

	result = assorted_lzfu_decompress(
	          NULL,
	          16,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_compressed_data,
	          (size_t) SSIZE_MAX + 1,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_compressed_data,
	          16,
	          NULL,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_compressed_data,
	          16,
	          uncompressed_data,
	          NULL,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	uncompressed_data_size = (size_t) SSIZE_MAX + 1;

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_compressed_data,
	          16,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	return( 0 );
}

/* The "Compressed RTF" example of [MS-OXRTFCP]
 */
uint8_t assorted_test_lzfu_rtf_compressed_data[ 49 ] = {
	0x2d, 0x00, 0x00, 0x00, 0x2b, 0x00, 0x00, 0x00, 0x4c, 0x5a, 0x46, 0x75, 0xf1, 0xc5, 0xc7, 0xa7,
	0x03, 0x00, 0x0a, 0x00, 0x72, 0x63, 0x70, 0x67, 0x31, 0x32, 0x35, 0x42, 0x32, 0x0a, 0xf3, 0x20,
	0x68, 0x65, 0x6c, 0x09, 0x00, 0x20, 0x62, 0x77, 0x05, 0xb0, 0x6c, 0x64, 0x7d, 0x0a, 0x80, 0x0f,
	0xa0 };

/* The literals "abc" with an uncompressed data size of 2 in the header
 */
uint8_t assorted_test_lzfu_literals_compressed_data[ 20 ] = {
	0x10, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x4c, 0x5a, 0x46, 0x75, 0xd0, 0x98, 0x65, 0xca,
	0x00, 0x61, 0x62, 0x63 };

/* A 2 byte reference with an uncompressed data size of 1 in the header
 */
uint8_t assorted_test_lzfu_reference_compressed_data[ 19 ] = {
	0x0f, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x4c, 0x5a, 0x46, 0x75, 0x37, 0x6a, 0xc2, 0x01,
	0x01, 0x00, 0x00 };

/* A reference that is cut off after its first byte
 */
uint8_t assorted_test_lzfu_truncated_compressed_data[ 18 ] = {
	0x0e, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x4c, 0x5a, 0x46, 0x75, 0x41, 0x31, 0x1b, 0x19,
	0x01, 0x00 };

/* An unsupported signature
 */
uint8_t assorted_test_lzfu_unsupported_compressed_data[ 18 ] = {
	0x0e, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x5a, 0x5a, 0x5a, 0x5a, 0xce, 0x51, 0xb5, 0x3a,
	0x00, 0x61 };

/* A checksum that does not match the data
 */
uint8_t assorted_test_lzfu_corrupted_compressed_data[ 18 ] = {
	0x0e, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x4c, 0x5a, 0x46, 0x75, 0x78, 0x56, 0x34, 0x12,
	0x00, 0x61 };

/* Tests the assorted_lzfu decompression functions with compressed data
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzfu_decompress_values(
     void )
{
	uint8_t uncompressed_data[ 64 ];

	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

	result = assorted_lzfu_get_uncompressed_data_size(
	          assorted_test_lzfu_rtf_compressed_data,
	          49,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 45 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The size is also determined, with a notification, if the header value does not match
	 */
	libcnotify_verbose_set(
	 1 );

	result = assorted_lzfu_get_uncompressed_data_size(
	          assorted_test_lzfu_literals_compressed_data,
	          20,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 4 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	uncompressed_data_size = 64;

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_rtf_compressed_data,
	          49,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 45 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libcnotify_verbose_set(
	 0 );

	/* The output ends with 2 zero bytes after the RTF
	 */
	result = memory_compare(
	          uncompressed_data,
	          "{\\rtf1\\ansi\\ansicpg1252\\pard hello world}\r\n\0\0",
	          45 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = assorted_lzfu_get_uncompressed_data_size(
	          assorted_test_lzfu_unsupported_compressed_data,
	          18,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	uncompressed_data_size = 64;

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_unsupported_compressed_data,
	          18,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 64 );

	uncompressed_data_size = 64;

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_corrupted_compressed_data,
	          18,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 64 );

	/* The uncompressed data is smaller than the size in the header
	 */
	uncompressed_data_size = 42;

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_rtf_compressed_data,
	          49,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 43 );

	/* The uncompressed data is too small for the last reference
	 */
	uncompressed_data_size = 43;

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_rtf_compressed_data,
	          49,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 45 );

	uncompressed_data_size = 2;

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_literals_compressed_data,
	          20,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 2 );

	uncompressed_data_size = 1;

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_reference_compressed_data,
	          19,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 2 );

	uncompressed_data_size = 64;

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_truncated_compressed_data,
	          18,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	libcnotify_verbose_set(
	 0 );

	return( 0 );
}

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the assorted_lzfu functions with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzfu_memory_failures(
     void )
{
	uint8_t uncompressed_data[ 64 ];

	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

	/* Test assorted_lzfu_get_uncompressed_data_size with memcpy failing
	 */
	uncompressed_data_size = 64;

	assorted_test_memcpy_attempts_before_fail = 0;

	result = assorted_lzfu_get_uncompressed_data_size(
	          assorted_test_lzfu_rtf_compressed_data,
	          49,
	          &uncompressed_data_size,
	          &error );

	if( assorted_test_memcpy_attempts_before_fail != -1 )
	{
		assorted_test_memcpy_attempts_before_fail = -1;
	}
	else
	{
		ASSORTED_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		ASSORTED_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test assorted_lzfu_get_uncompressed_data_size with memset failing
	 */
	uncompressed_data_size = 64;

	assorted_test_memset_attempts_before_fail = 0;

	result = assorted_lzfu_get_uncompressed_data_size(
	          assorted_test_lzfu_rtf_compressed_data,
	          49,
	          &uncompressed_data_size,
	          &error );

	if( assorted_test_memset_attempts_before_fail != -1 )
	{
		assorted_test_memset_attempts_before_fail = -1;
	}
	else
	{
		ASSORTED_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		ASSORTED_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test assorted_lzfu_decompress with memcpy failing
	 */
	uncompressed_data_size = 64;

	assorted_test_memcpy_attempts_before_fail = 0;

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_rtf_compressed_data,
	          49,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	if( assorted_test_memcpy_attempts_before_fail != -1 )
	{
		assorted_test_memcpy_attempts_before_fail = -1;
	}
	else
	{
		ASSORTED_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		ASSORTED_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test assorted_lzfu_decompress with memset failing
	 */
	uncompressed_data_size = 64;

	assorted_test_memset_attempts_before_fail = 0;

	result = assorted_lzfu_decompress(
	          assorted_test_lzfu_rtf_compressed_data,
	          49,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	if( assorted_test_memset_attempts_before_fail != -1 )
	{
		assorted_test_memset_attempts_before_fail = -1;
	}
	else
	{
		ASSORTED_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		ASSORTED_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	assorted_test_memcpy_attempts_before_fail = -1;
	assorted_test_memset_attempts_before_fail = -1;

	return( 0 );
}

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

/* Tests the assorted_lzfu_compress function, which is not implemented
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzfu_compress(
     void )
{
	uint8_t uncompressed_data[ 64 ];

	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

	uncompressed_data_size = 64;

	result = assorted_lzfu_compress(
	          assorted_test_lzfu_rtf_compressed_data,
	          16,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases
	 */
	result = assorted_lzfu_compress(
	          NULL,
	          16,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = assorted_lzfu_compress(
	          assorted_test_lzfu_rtf_compressed_data,
	          (size_t) SSIZE_MAX + 1,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = assorted_lzfu_compress(
	          assorted_test_lzfu_rtf_compressed_data,
	          16,
	          NULL,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = assorted_lzfu_compress(
	          assorted_test_lzfu_rtf_compressed_data,
	          16,
	          uncompressed_data,
	          NULL,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 64 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc ASSORTED_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] ASSORTED_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc ASSORTED_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] ASSORTED_TEST_ATTRIBUTE_UNUSED )
#endif
{
	ASSORTED_TEST_UNREFERENCED_PARAMETER( argc )
	ASSORTED_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_DEBUG_OUTPUT ) && defined( ASSORTED_TEST_LZFU_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ )

	ASSORTED_TEST_RUN(
	 "assorted_lzfu_get_uncompressed_data_size",
	 assorted_test_lzfu_get_uncompressed_data_size );

	/* TODO add tests for lzfu_compress */

	ASSORTED_TEST_RUN(
	 "assorted_lzfu_decompress",
	 assorted_test_lzfu_decompress );

	ASSORTED_TEST_RUN(
	 "assorted_lzfu_decompress",
	 assorted_test_lzfu_decompress_values );

	ASSORTED_TEST_RUN(
	 "assorted_lzfu_compress",
	 assorted_test_lzfu_compress );

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	ASSORTED_TEST_RUN(
	 "assorted_lzfu_memory_failures",
	 assorted_test_lzfu_memory_failures );

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( __GNUC__ ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) */
}

