/*
 * LZMA (un)compression testing program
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

#include "../src/assorted_bit_stream.h"
#include "../src/assorted_lzma.h"

/* Define to make assorted_test_lzma generate verbose output
#define ASSORTED_TEST_LZMA_VERBOSE
 */

/* Three literals "a", a short repeat and a match, which ends the block
 */
uint8_t assorted_test_lzma_literals_bit_stream[ 6 ] = {
	0x00, 0x30, 0x98, 0x4c, 0x39, 0x00 };

/* Four literals "a" and repeats 0 to 3 with lengths of 3, 11, 19 and 2
 */
uint8_t assorted_test_lzma_repeats_bit_stream[ 11 ] = {
	0x00, 0x30, 0x98, 0x4c, 0x26, 0x1d, 0x1e, 0x8f, 0xb0, 0x1f, 0x84 };

/* A first byte that is not 0
 */
uint8_t assorted_test_lzma_invalid_first_byte_bit_stream[ 2 ] = {
	0x01, 0x80 };

/* A bit stream that ends in a literal
 */
uint8_t assorted_test_lzma_cut_literal_bit_stream[ 11 ] = {
	0x00, 0x30, 0x98, 0x4c, 0x26, 0x13, 0x09, 0x84, 0xc2, 0x61, 0x30 };

/* A bit stream that ends in the length of a repeat
 */
uint8_t assorted_test_lzma_cut_length_bit_stream[ 11 ] = {
	0x00, 0x30, 0x98, 0x4c, 0x26, 0x13, 0x09, 0x84, 0xc2, 0x61, 0xe8 };

/* A stream header
 */
uint8_t assorted_test_lzma_stream_header[ 12 ] = {
	0xfd, 0x37, 0x7a, 0x58, 0x5a, 0x00, 0x00, 0x04, 0xe6, 0xd6, 0xb4, 0x46 };

/* A stream footer
 */
uint8_t assorted_test_lzma_stream_footer[ 12 ] = {
	0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x04, 0x59, 0x5a };

/* A block header of 12 bytes
 */
uint8_t assorted_test_lzma_block_header[ 12 ] = {
	0x02, 0x00, 0x21, 0x01, 0x16, 0x00, 0x00, 0x00, 0x74, 0x2f, 0xe5, 0xa3 };

/* A LZMA2 chunk with properties and the literals, followed by the end marker
 */
uint8_t assorted_test_lzma_lzma2_data[ 13 ] = {
	0xe0, 0x00, 0x03, 0x00, 0x05, 0x5d, 0x00, 0x30, 0x98, 0x4c, 0x39, 0x00, 0x00 };

/* A LZMA2 chunk without properties
 */
uint8_t assorted_test_lzma_lzma2_no_properties_data[ 12 ] = {
	0x80, 0x00, 0x03, 0x00, 0x05, 0x00, 0x30, 0x98, 0x4c, 0x39, 0x00, 0x00 };

/* An invalid control code
 */
uint8_t assorted_test_lzma_lzma2_invalid_control_data[ 6 ] = {
	0x02, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* A chunk without the uncompressed size
 */
uint8_t assorted_test_lzma_lzma2_cut_size_data[ 2 ] = {
	0x80, 0x00 };

/* An uncompressed chunk that is cut off
 */
uint8_t assorted_test_lzma_lzma2_cut_chunk_size_data[ 3 ] = {
	0x01, 0x00, 0x00 };

/* A chunk that ends after the uncompressed size
 */
uint8_t assorted_test_lzma_lzma2_missing_chunk_size_data[ 3 ] = {
	0x80, 0x00, 0x03 };

/* A chunk without the properties
 */
uint8_t assorted_test_lzma_lzma2_cut_properties_data[ 5 ] = {
	0xc0, 0x00, 0x03, 0x00, 0x00 };

/* A chunk size that exceeds the data
 */
uint8_t assorted_test_lzma_lzma2_large_chunk_data[ 6 ] = {
	0x80, 0x00, 0x03, 0x00, 0x40, 0x00 };

/* A chunk size that exceeds the remaining data
 */
uint8_t assorted_test_lzma_lzma2_cut_chunk_data[ 6 ] = {
	0x80, 0x00, 0x03, 0x00, 0x03, 0x00 };

/* A chunk with an invalid LZMA bit stream
 */
uint8_t assorted_test_lzma_lzma2_invalid_stream_data[ 7 ] = {
	0x80, 0x00, 0x03, 0x00, 0x01, 0x01, 0x80 };

/* A stream without index and footer
 */
uint8_t assorted_test_lzma_truncated_stream[ 37 ] = {
	0xfd, 0x37, 0x7a, 0x58, 0x5a, 0x00, 0x00, 0x04, 0xe6, 0xd6, 0xb4, 0x46, 0x02, 0x00, 0x21, 0x01,
	0x16, 0x00, 0x00, 0x00, 0x74, 0x2f, 0xe5, 0xa3, 0xe0, 0x00, 0x03, 0x00, 0x05, 0x5d, 0x00, 0x30,
	0x98, 0x4c, 0x39, 0x00, 0x00 };

/* A stream with an invalid control code
 */
uint8_t assorted_test_lzma_invalid_chunk_stream[ 28 ] = {
	0xfd, 0x37, 0x7a, 0x58, 0x5a, 0x00, 0x00, 0x04, 0xe6, 0xd6, 0xb4, 0x46, 0x02, 0x00, 0x21, 0x01,
	0x16, 0x00, 0x00, 0x00, 0x74, 0x2f, 0xe5, 0xa3, 0x02, 0x00, 0x00, 0x00 };

/* A stream with an invalid block header
 */
uint8_t assorted_test_lzma_invalid_block_stream[ 16 ] = {
	0xfd, 0x37, 0x7a, 0x58, 0x5a, 0x00, 0x00, 0x04, 0xe6, 0xd6, 0xb4, 0x46, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ )

/* Tests that the assorted_lzma_read_lzma function returns a specific error
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzma_read_lzma_invalid_data(
     const uint8_t *compressed_data,
     size_t compressed_data_size,
     size_t compressed_data_offset,
     size_t uncompressed_data_size,
     int error_domain,
     int error_code )
{
	uint8_t uncompressed_data[ 512 ];

	assorted_bit_stream_t *bit_stream = NULL;
	libcerror_error_t *error          = NULL;
	size_t uncompressed_data_offset   = 0;
	int result                        = 0;

	result = assorted_bit_stream_initialize(
	          &bit_stream,
	          compressed_data,
	          compressed_data_size,
	          compressed_data_offset,
	          ASSORTED_BIT_STREAM_STORAGE_TYPE_BYTE_FRONT_TO_BACK,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_lzma_read_lzma(
	          bit_stream,
	          uncompressed_data,
	          uncompressed_data_size,
	          &uncompressed_data_offset,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          error_domain,
	          error_code );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_offset",
	 uncompressed_data_offset,
	 (size_t) 0 );

	result = assorted_bit_stream_free(
	          &bit_stream,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( bit_stream != NULL )
	{
		assorted_bit_stream_free(
		 &bit_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the assorted_lzma_read_lzma function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzma_read_lzma(
     void )
{
	uint8_t uncompressed_data[ 512 ];

	assorted_bit_stream_t *bit_stream = NULL;
	libcerror_error_t *error          = NULL;
	size_t data_offset                = 0;
	size_t uncompressed_data_offset   = 0;
	int result                        = 0;

	uncompressed_data_offset = 0;

	result = assorted_bit_stream_initialize(
	          &bit_stream,
	          assorted_test_lzma_literals_bit_stream,
	          6,
	          0,
	          ASSORTED_BIT_STREAM_STORAGE_TYPE_BYTE_FRONT_TO_BACK,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_lzma_read_lzma(
	          bit_stream,
	          uncompressed_data,
	          512,
	          &uncompressed_data_offset,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_offset",
	 uncompressed_data_offset,
	 (size_t) 4 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( data_offset = 0;
	     data_offset < 4;
	     data_offset++ )
	{
		ASSORTED_TEST_ASSERT_EQUAL_UINT8(
		 "uncompressed_data[ data_offset ]",
		 uncompressed_data[ data_offset ],
		 (uint8_t) 'a' );
	}
	result = assorted_bit_stream_free(
	          &bit_stream,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	uncompressed_data_offset = 0;

	result = assorted_bit_stream_initialize(
	          &bit_stream,
	          assorted_test_lzma_repeats_bit_stream,
	          11,
	          0,
	          ASSORTED_BIT_STREAM_STORAGE_TYPE_BYTE_FRONT_TO_BACK,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_lzma_read_lzma(
	          bit_stream,
	          uncompressed_data,
	          512,
	          &uncompressed_data_offset,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_offset",
	 uncompressed_data_offset,
	 (size_t) 39 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( data_offset = 0;
	     data_offset < 39;
	     data_offset++ )
	{
		ASSORTED_TEST_ASSERT_EQUAL_UINT8(
		 "uncompressed_data[ data_offset ]",
		 uncompressed_data[ data_offset ],
		 (uint8_t) 'a' );
	}
	result = assorted_bit_stream_free(
	          &bit_stream,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	uncompressed_data_offset = 0;

	result = assorted_bit_stream_initialize(
	          &bit_stream,
	          assorted_test_lzma_literals_bit_stream,
	          6,
	          0,
	          ASSORTED_BIT_STREAM_STORAGE_TYPE_BYTE_FRONT_TO_BACK,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_lzma_read_lzma(
	          NULL,
	          uncompressed_data,
	          512,
	          &uncompressed_data_offset,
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

	result = assorted_lzma_read_lzma(
	          bit_stream,
	          NULL,
	          512,
	          &uncompressed_data_offset,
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

	result = assorted_lzma_read_lzma(
	          bit_stream,
	          uncompressed_data,
	          (size_t) SSIZE_MAX + 1,
	          &uncompressed_data_offset,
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

	result = assorted_lzma_read_lzma(
	          bit_stream,
	          uncompressed_data,
	          512,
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

	uncompressed_data_offset = (size_t) SSIZE_MAX + 1;

	result = assorted_lzma_read_lzma(
	          bit_stream,
	          uncompressed_data,
	          512,
	          &uncompressed_data_offset,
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

	result = assorted_bit_stream_free(
	          &bit_stream,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Too little data for the first byte
	 */
	result = assorted_test_lzma_read_lzma_invalid_data(
	          assorted_test_lzma_literals_bit_stream,
	          6,
	          6,
	          512,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* No room for the third literal
	 */
	result = assorted_test_lzma_read_lzma_invalid_data(
	          assorted_test_lzma_literals_bit_stream,
	          6,
	          0,
	          2,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* No room for the short repeat
	 */
	result = assorted_test_lzma_read_lzma_invalid_data(
	          assorted_test_lzma_literals_bit_stream,
	          6,
	          0,
	          3,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* No room for the first repeat
	 */
	result = assorted_test_lzma_read_lzma_invalid_data(
	          assorted_test_lzma_repeats_bit_stream,
	          11,
	          0,
	          6,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A first byte that is not 0
	 */
	result = assorted_test_lzma_read_lzma_invalid_data(
	          assorted_test_lzma_invalid_first_byte_bit_stream,
	          2,
	          0,
	          512,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A bit stream that ends in a literal
	 */
	result = assorted_test_lzma_read_lzma_invalid_data(
	          assorted_test_lzma_cut_literal_bit_stream,
	          11,
	          0,
	          512,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A bit stream that ends in the length of a repeat
	 */
	result = assorted_test_lzma_read_lzma_invalid_data(
	          assorted_test_lzma_cut_length_bit_stream,
	          11,
	          0,
	          512,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( bit_stream != NULL )
	{
		assorted_bit_stream_free(
		 &bit_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the assorted_lzma_read_stream_header function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzma_read_stream_header(
     void )
{
	uint8_t data[ 12 ];

	libcerror_error_t *error      = NULL;
	size_t compressed_data_offset = 0;
	size_t data_offset            = 0;
	size_t signature_offset       = 0;
	int result                    = 0;

	result = assorted_lzma_read_stream_header(
	          assorted_test_lzma_stream_header,
	          12,
	          &compressed_data_offset,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "compressed_data_offset",
	 compressed_data_offset,
	 (size_t) 12 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	compressed_data_offset = 0;

	result = assorted_lzma_read_stream_header(
	          NULL,
	          12,
	          &compressed_data_offset,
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

	result = assorted_lzma_read_stream_header(
	          assorted_test_lzma_stream_header,
	          11,
	          &compressed_data_offset,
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

	result = assorted_lzma_read_stream_header(
	          assorted_test_lzma_stream_header,
	          (size_t) SSIZE_MAX + 1,
	          &compressed_data_offset,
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

	result = assorted_lzma_read_stream_header(
	          assorted_test_lzma_stream_header,
	          12,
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

	compressed_data_offset = 12;

	result = assorted_lzma_read_stream_header(
	          assorted_test_lzma_stream_header,
	          12,
	          &compressed_data_offset,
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
	 "compressed_data_offset",
	 compressed_data_offset,
	 (size_t) 12 );

	/* A signature with a single byte changed
	 */
	for( signature_offset = 0;
	     signature_offset < 6;
	     signature_offset++ )
	{
		for( data_offset = 0;
		     data_offset < 12;
		     data_offset++ )
		{
			data[ data_offset ] = assorted_test_lzma_stream_header[ data_offset ];
		}
		data[ signature_offset ] ^= 0xff;

		compressed_data_offset = 0;

		result = assorted_lzma_read_stream_header(
		          data,
		          12,
		          &compressed_data_offset,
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
		 "compressed_data_offset",
		 compressed_data_offset,
		 (size_t) 0 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the assorted_lzma_read_stream_footer function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzma_read_stream_footer(
     void )
{
	uint8_t data[ 12 ];

	libcerror_error_t *error      = NULL;
	size_t compressed_data_offset = 0;
	size_t data_offset            = 0;
	size_t signature_offset       = 0;
	int result                    = 0;

	result = assorted_lzma_read_stream_footer(
	          assorted_test_lzma_stream_footer,
	          12,
	          &compressed_data_offset,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "compressed_data_offset",
	 compressed_data_offset,
	 (size_t) 12 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	compressed_data_offset = 0;

	result = assorted_lzma_read_stream_footer(
	          NULL,
	          12,
	          &compressed_data_offset,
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

	result = assorted_lzma_read_stream_footer(
	          assorted_test_lzma_stream_footer,
	          11,
	          &compressed_data_offset,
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

	result = assorted_lzma_read_stream_footer(
	          assorted_test_lzma_stream_footer,
	          (size_t) SSIZE_MAX + 1,
	          &compressed_data_offset,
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

	result = assorted_lzma_read_stream_footer(
	          assorted_test_lzma_stream_footer,
	          12,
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

	compressed_data_offset = 12;

	result = assorted_lzma_read_stream_footer(
	          assorted_test_lzma_stream_footer,
	          12,
	          &compressed_data_offset,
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
	 "compressed_data_offset",
	 compressed_data_offset,
	 (size_t) 12 );

	/* A signature with a single byte changed
	 */
	for( signature_offset = 10;
	     signature_offset < 12;
	     signature_offset++ )
	{
		for( data_offset = 0;
		     data_offset < 12;
		     data_offset++ )
		{
			data[ data_offset ] = assorted_test_lzma_stream_footer[ data_offset ];
		}
		data[ signature_offset ] ^= 0xff;

		compressed_data_offset = 0;

		result = assorted_lzma_read_stream_footer(
		          data,
		          12,
		          &compressed_data_offset,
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
		 "compressed_data_offset",
		 compressed_data_offset,
		 (size_t) 0 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the assorted_lzma_read_block_header function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzma_read_block_header(
     void )
{
	uint8_t data[ 12 ];

	libcerror_error_t *error      = NULL;
	size_t compressed_data_offset = 0;
	int result                    = 0;

	result = assorted_lzma_read_block_header(
	          assorted_test_lzma_block_header,
	          12,
	          &compressed_data_offset,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "compressed_data_offset",
	 compressed_data_offset,
	 (size_t) 12 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	compressed_data_offset = 0;

	result = assorted_lzma_read_block_header(
	          NULL,
	          12,
	          &compressed_data_offset,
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

	result = assorted_lzma_read_block_header(
	          assorted_test_lzma_block_header,
	          0,
	          &compressed_data_offset,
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

	result = assorted_lzma_read_block_header(
	          assorted_test_lzma_block_header,
	          (size_t) SSIZE_MAX + 1,
	          &compressed_data_offset,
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

	result = assorted_lzma_read_block_header(
	          assorted_test_lzma_block_header,
	          12,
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

	compressed_data_offset = 12;

	result = assorted_lzma_read_block_header(
	          assorted_test_lzma_block_header,
	          12,
	          &compressed_data_offset,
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
	 "compressed_data_offset",
	 compressed_data_offset,
	 (size_t) 12 );

	/* A header size smaller than 6, larger than the data and larger than the remaining data
	 */
	compressed_data_offset = 1;

	result = assorted_lzma_read_block_header(
	          assorted_test_lzma_block_header,
	          12,
	          &compressed_data_offset,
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

	compressed_data_offset = 0;

	result = assorted_lzma_read_block_header(
	          assorted_test_lzma_block_header,
	          11,
	          &compressed_data_offset,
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

	data[ 0 ] = 0;
	data[ 1 ] = 2;

	result = assorted_lzma_read_block_header(
	          data,
	          12,
	          &compressed_data_offset,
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

	compressed_data_offset = 1;

	result = assorted_lzma_read_block_header(
	          data,
	          12,
	          &compressed_data_offset,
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
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests that the assorted_lzma_read_lzma2_block function returns a specific error
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzma_read_lzma2_block_invalid_data(
     const uint8_t *compressed_data,
     size_t compressed_data_size,
     size_t uncompressed_data_size,
     int error_domain,
     int error_code )
{
	uint8_t uncompressed_data[ 512 ];

	libcerror_error_t *error        = NULL;
	size_t compressed_data_offset   = 0;
	size_t uncompressed_data_offset = 0;
	int result                      = 0;

	result = assorted_lzma_read_lzma2_block(
	          compressed_data,
	          compressed_data_size,
	          &compressed_data_offset,
	          uncompressed_data,
	          uncompressed_data_size,
	          &uncompressed_data_offset,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          error_domain,
	          error_code );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "compressed_data_offset",
	 compressed_data_offset,
	 (size_t) 0 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_offset",
	 uncompressed_data_offset,
	 (size_t) 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the assorted_lzma_read_lzma2_block function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzma_read_lzma2_block(
     void )
{
	uint8_t uncompressed_data[ 512 ];

	libcerror_error_t *error        = NULL;
	size_t compressed_data_offset   = 0;
	size_t data_offset              = 0;
	size_t uncompressed_data_offset = 0;
	int result                      = 0;

	for( data_offset = 0;
	     data_offset < 4;
	     data_offset++ )
	{
		uncompressed_data[ data_offset ] = 0;
	}
	compressed_data_offset   = 0;
	uncompressed_data_offset = 0;

	result = assorted_lzma_read_lzma2_block(
	          assorted_test_lzma_lzma2_data,
	          13,
	          &compressed_data_offset,
	          uncompressed_data,
	          512,
	          &uncompressed_data_offset,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "compressed_data_offset",
	 compressed_data_offset,
	 (size_t) 13 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( data_offset = 0;
	     data_offset < 4;
	     data_offset++ )
	{
		ASSORTED_TEST_ASSERT_EQUAL_UINT8(
		 "uncompressed_data[ data_offset ]",
		 uncompressed_data[ data_offset ],
		 (uint8_t) 'a' );
	}
	for( data_offset = 0;
	     data_offset < 4;
	     data_offset++ )
	{
		uncompressed_data[ data_offset ] = 0;
	}
	compressed_data_offset   = 0;
	uncompressed_data_offset = 0;

	result = assorted_lzma_read_lzma2_block(
	          assorted_test_lzma_lzma2_no_properties_data,
	          12,
	          &compressed_data_offset,
	          uncompressed_data,
	          512,
	          &uncompressed_data_offset,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "compressed_data_offset",
	 compressed_data_offset,
	 (size_t) 12 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( data_offset = 0;
	     data_offset < 4;
	     data_offset++ )
	{
		ASSORTED_TEST_ASSERT_EQUAL_UINT8(
		 "uncompressed_data[ data_offset ]",
		 uncompressed_data[ data_offset ],
		 (uint8_t) 'a' );
	}
	/* Test error cases
	 */
	compressed_data_offset   = 0;
	uncompressed_data_offset = 0;

	result = assorted_lzma_read_lzma2_block(
	          NULL,
	          13,
	          &compressed_data_offset,
	          uncompressed_data,
	          512,
	          &uncompressed_data_offset,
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

	result = assorted_lzma_read_lzma2_block(
	          assorted_test_lzma_lzma2_data,
	          0,
	          &compressed_data_offset,
	          uncompressed_data,
	          512,
	          &uncompressed_data_offset,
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

	result = assorted_lzma_read_lzma2_block(
	          assorted_test_lzma_lzma2_data,
	          (size_t) SSIZE_MAX + 1,
	          &compressed_data_offset,
	          uncompressed_data,
	          512,
	          &uncompressed_data_offset,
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

	result = assorted_lzma_read_lzma2_block(
	          assorted_test_lzma_lzma2_data,
	          13,
	          NULL,
	          uncompressed_data,
	          512,
	          &uncompressed_data_offset,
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

	result = assorted_lzma_read_lzma2_block(
	          assorted_test_lzma_lzma2_data,
	          13,
	          &compressed_data_offset,
	          NULL,
	          512,
	          &uncompressed_data_offset,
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

	result = assorted_lzma_read_lzma2_block(
	          assorted_test_lzma_lzma2_data,
	          13,
	          &compressed_data_offset,
	          uncompressed_data,
	          (size_t) SSIZE_MAX + 1,
	          &uncompressed_data_offset,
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

	result = assorted_lzma_read_lzma2_block(
	          assorted_test_lzma_lzma2_data,
	          13,
	          &compressed_data_offset,
	          uncompressed_data,
	          512,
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

	uncompressed_data_offset = (size_t) SSIZE_MAX + 1;

	result = assorted_lzma_read_lzma2_block(
	          assorted_test_lzma_lzma2_data,
	          13,
	          &compressed_data_offset,
	          uncompressed_data,
	          512,
	          &uncompressed_data_offset,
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

	/* An invalid control code
	 */
	result = assorted_test_lzma_read_lzma2_block_invalid_data(
	          assorted_test_lzma_lzma2_invalid_control_data,
	          6,
	          512,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A chunk without the uncompressed size
	 */
	result = assorted_test_lzma_read_lzma2_block_invalid_data(
	          assorted_test_lzma_lzma2_cut_size_data,
	          2,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* An uncompressed chunk that is cut off
	 */
	result = assorted_test_lzma_read_lzma2_block_invalid_data(
	          assorted_test_lzma_lzma2_cut_chunk_size_data,
	          3,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A chunk that ends after the uncompressed size
	 */
	result = assorted_test_lzma_read_lzma2_block_invalid_data(
	          assorted_test_lzma_lzma2_missing_chunk_size_data,
	          3,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A chunk without the properties
	 */
	result = assorted_test_lzma_read_lzma2_block_invalid_data(
	          assorted_test_lzma_lzma2_cut_properties_data,
	          5,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A chunk size that exceeds the data
	 */
	result = assorted_test_lzma_read_lzma2_block_invalid_data(
	          assorted_test_lzma_lzma2_large_chunk_data,
	          6,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A chunk size that exceeds the remaining data
	 */
	result = assorted_test_lzma_read_lzma2_block_invalid_data(
	          assorted_test_lzma_lzma2_cut_chunk_data,
	          6,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A chunk with an invalid LZMA bit stream
	 */
	result = assorted_test_lzma_read_lzma2_block_invalid_data(
	          assorted_test_lzma_lzma2_invalid_stream_data,
	          7,
	          512,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The chunk does not fit in the uncompressed data
	 */
	result = assorted_test_lzma_read_lzma2_block_invalid_data(
	          assorted_test_lzma_lzma2_data,
	          13,
	          2,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the assorted_lzma_decompress function with incomplete and invalid data
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzma_decompress(
     void )
{
	uint8_t uncompressed_data[ 16 ];

	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 16;
	int result                    = 0;

	/* Test error cases
	 */
	result = assorted_lzma_decompress(
	          assorted_test_lzma_truncated_stream,
	          37,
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

	result = assorted_lzma_decompress(
	          assorted_test_lzma_invalid_chunk_stream,
	          28,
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

	result = assorted_lzma_decompress(
	          assorted_test_lzma_invalid_block_stream,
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

	result = assorted_lzma_decompress(
	          assorted_test_lzma_truncated_stream,
	          11,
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

	result = assorted_lzma_decompress(
	          NULL,
	          37,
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

	result = assorted_lzma_decompress(
	          assorted_test_lzma_truncated_stream,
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

	result = assorted_lzma_decompress(
	          assorted_test_lzma_truncated_stream,
	          37,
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

	result = assorted_lzma_decompress(
	          assorted_test_lzma_truncated_stream,
	          37,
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
	 (size_t) 16 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_ASSORTED_TEST_MEMORY )

/* Tests the assorted_lzma_read_lzma2_block function with malloc failing
 * Returns 1 if successful or 0 if not
 */
int assorted_test_lzma_memory_failures(
     void )
{
	uint8_t uncompressed_data[ 512 ];

	libcerror_error_t *error        = NULL;
	size_t compressed_data_offset   = 0;
	size_t uncompressed_data_offset = 0;
	int result                      = 0;

	compressed_data_offset   = 0;
	uncompressed_data_offset = 0;

	assorted_test_malloc_attempts_before_fail = 0;

	result = assorted_lzma_read_lzma2_block(
	          assorted_test_lzma_lzma2_data,
	          13,
	          &compressed_data_offset,
	          uncompressed_data,
	          512,
	          &uncompressed_data_offset,
	          &error );

	if( assorted_test_malloc_attempts_before_fail != -1 )
	{
		assorted_test_malloc_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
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
	assorted_test_malloc_attempts_before_fail = -1;

	return( 0 );
}

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) */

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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( ASSORTED_TEST_LZMA_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ )

	ASSORTED_TEST_RUN(
	 "assorted_lzma_read_stream_header",
	 assorted_test_lzma_read_stream_header );

	ASSORTED_TEST_RUN(
	 "assorted_lzma_read_block_header",
	 assorted_test_lzma_read_block_header );

	ASSORTED_TEST_RUN(
	 "assorted_lzma_read_lzma",
	 assorted_test_lzma_read_lzma );

	ASSORTED_TEST_RUN(
	 "assorted_lzma_read_lzma2_block",
	 assorted_test_lzma_read_lzma2_block );

	ASSORTED_TEST_RUN(
	 "assorted_lzma_read_stream_footer",
	 assorted_test_lzma_read_stream_footer );

	ASSORTED_TEST_RUN(
	 "assorted_lzma_decompress",
	 assorted_test_lzma_decompress );

#if defined( HAVE_ASSORTED_TEST_MEMORY )

	ASSORTED_TEST_RUN(
	 "assorted_lzma_memory_failures",
	 assorted_test_lzma_memory_failures );

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) */

#endif /* defined( __GNUC__ ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) */
}

