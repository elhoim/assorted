/*
 * Microsoft Search (de)compression testing program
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

#include "../src/assorted_mssearch.h"

/* Define to make assorted_test_mssearch generate verbose output
#define ASSORTED_TEST_MSSEARCH_VERBOSE
 */

/* Bit stream of "abcabc" followed by a match of 9 bytes at distance 3
 */
uint8_t assorted_test_mssearch_match_bit_stream[ 12 ] = {
	0x98, 0x30, 0x66, 0x8c, 0x11, 0x13, 0x2d, 0x8e, 0x00, 0x80, 0x00, 0x00 };

/* Bit stream of "ab", a match of 30 bytes, which uses an additional size byte, and "c"
 */
uint8_t assorted_test_mssearch_extended_bit_stream[ 9 ] = {
	0x98, 0x30, 0xe3, 0xa3, 0x00, 0x1c, 0x0c, 0x00, 0x00 };

/* Bit stream of "ab", a match of 300 bytes, which uses an additional 16-bit size, and "c"
 */
uint8_t assorted_test_mssearch_extended16_bit_stream[ 11 ] = {
	0x98, 0x30, 0xe3, 0xa3, 0x00, 0x1c, 0xff, 0x29, 0x01, 0x00, 0x00 };

/* Bit stream of "abckjkaikkkk" with the long code sizes
 */
uint8_t assorted_test_mssearch_long_bit_stream[ 16 ] = {
	0xff, 0x5b, 0xdf, 0x7f, 0xfe, 0xf9, 0xdf, 0xff, 0xff, 0xfb, 0xef, 0x7f, 0x00, 0xfe, 0x00, 0x00 };

/* Bit stream of "abcdef", a match of 3 bytes at distance 4, whose offset bits need a refill, and "g"
 */
uint8_t assorted_test_mssearch_offsetbits_bit_stream[ 14 ] = {
	0x98, 0x30, 0x66, 0x8c, 0x29, 0x43, 0x40, 0x9a, 0xe0, 0x19, 0x00, 0x00, 0x00, 0x00 };

/* Bit stream of "abc", a match of 30 bytes at distance 3, whose symbol needs a refill, and "d"
 */
uint8_t assorted_test_mssearch_refill_bit_stream[ 11 ] = {
	0x98, 0x30, 0x71, 0x8c, 0x92, 0xf9, 0x00, 0x00, 0x0c, 0x00, 0x00 };

/* Bit stream of a match before any byte was decompressed
 */
uint8_t assorted_test_mssearch_offset_bit_stream[ 6 ] = {
	0x40, 0x80, 0x00, 0x00, 0x00, 0x00 };

/* Bit stream of a match with a 16-bit size that is too small
 */
uint8_t assorted_test_mssearch_short16_bit_stream[ 11 ] = {
	0x98, 0x30, 0xe8, 0xa3, 0x00, 0x00, 0xff, 0x64, 0x00, 0x00, 0x00 };

/* Encoded data of the values 0 to 15
 */
uint8_t assorted_test_mssearch_encoded_data[ 16 ] = {
	0x03, 0x01, 0x00, 0x05, 0x03, 0x01, 0x00, 0x05, 0x03, 0x01, 0x00, 0x05, 0x03, 0x01, 0x00, 0x05 };

/* Two runs with the high byte 0x00 and 0x01, and a trailing size byte
 */
uint8_t assorted_test_mssearch_run_length_data[ 9 ] = {
	0x03, 0x00, 0x61, 0x62, 0x63, 0x01, 0x01, 0x64, 0x00 };

/* A run of 5 characters that is cut off after 2
 */
uint8_t assorted_test_mssearch_run_length_cut_data[ 4 ] = {
	0x05, 0x00, 0x61, 0x62 };

#if defined( __GNUC__ )

/* Sets byte-indexed compressed data with a code size table where every symbol uses 9 bits
 * Returns the size of the compressed data
 */
size_t assorted_test_mssearch_set_compressed_data(
        uint8_t *compressed_data,
        uint16_t uncompressed_data_size,
        const uint8_t *bit_stream,
        size_t bit_stream_size )
{
	size_t data_offset = 0;

	compressed_data[ 0 ] = (uint8_t) ( uncompressed_data_size & 0xff );
	compressed_data[ 1 ] = (uint8_t) ( uncompressed_data_size >> 8 );

	for( data_offset = 2;
	     data_offset < 258;
	     data_offset++ )
	{
		compressed_data[ data_offset ] = 0x99;
	}
	for( data_offset = 0;
	     data_offset < bit_stream_size;
	     data_offset++ )
	{
		compressed_data[ 258 + data_offset ] = bit_stream[ data_offset ];
	}
	return( 258 + bit_stream_size );
}

/* Sets a code size table where the symbols from 'a' use 1, 2, 3, etc. bits,
 * and both the last symbol and the end-of-stream symbol use the maximum number of bits
 */
void assorted_test_mssearch_set_code_sizes(
      uint8_t *compressed_data,
      uint8_t maximum_code_size )
{
	size_t symbol     = 0;
	uint8_t code_size = 0;

	for( symbol = 2;
	     symbol < 258;
	     symbol++ )
	{
		compressed_data[ symbol ] = 0;
	}
	for( code_size = 1;
	     code_size <= maximum_code_size;
	     code_size++ )
	{
		symbol = (size_t) 'a' + code_size - 1;

		compressed_data[ 2 + ( symbol / 2 ) ] |= (uint8_t) ( code_size << ( 4 * ( symbol % 2 ) ) );
	}
	compressed_data[ 2 + 128 ] = maximum_code_size;
}

/* Tests the assorted_mssearch_decompress_byte_indexed_compressed_data function with compressed data
 * Returns 1 if successful or 0 if not
 */
int assorted_test_mssearch_decompress_byte_indexed_compressed_data_values(
     void )
{
	uint8_t compressed_data[ 300 ];
	uint8_t uncompressed_data[ 512 ];

	libcerror_error_t *error      = NULL;
	size_t compressed_data_size   = 0;
	size_t data_offset            = 0;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        15,
	                        assorted_test_mssearch_match_bit_stream,
	                        12 );

	result = assorted_mssearch_get_byte_index_uncompressed_data_size(
	          compressed_data,
	          compressed_data_size,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 15 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          512,
	          compressed_data,
	          compressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          "abcabcabcabcabc",
	          15 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        33,
	                        assorted_test_mssearch_extended_bit_stream,
	                        9 );

	result = assorted_mssearch_get_byte_index_uncompressed_data_size(
	          compressed_data,
	          compressed_data_size,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 33 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          512,
	          compressed_data,
	          compressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( data_offset = 0;
	     data_offset < 32;
	     data_offset++ )
	{
		ASSORTED_TEST_ASSERT_EQUAL_UINT8(
		 "uncompressed_data[ data_offset ]",
		 uncompressed_data[ data_offset ],
		 (uint8_t) ( ( data_offset % 2 ) == 0 ? 'a' : 'b' ) );
	}
	ASSORTED_TEST_ASSERT_EQUAL_UINT8(
	 "uncompressed_data[ 32 ]",
	 uncompressed_data[ 32 ],
	 (uint8_t) 'c' );

	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        303,
	                        assorted_test_mssearch_extended16_bit_stream,
	                        11 );

	result = assorted_mssearch_get_byte_index_uncompressed_data_size(
	          compressed_data,
	          compressed_data_size,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 303 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          512,
	          compressed_data,
	          compressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( data_offset = 0;
	     data_offset < 302;
	     data_offset++ )
	{
		ASSORTED_TEST_ASSERT_EQUAL_UINT8(
		 "uncompressed_data[ data_offset ]",
		 uncompressed_data[ data_offset ],
		 (uint8_t) ( ( data_offset % 2 ) == 0 ? 'a' : 'b' ) );
	}
	ASSORTED_TEST_ASSERT_EQUAL_UINT8(
	 "uncompressed_data[ 302 ]",
	 uncompressed_data[ 302 ],
	 (uint8_t) 'c' );

	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        12,
	                        assorted_test_mssearch_long_bit_stream,
	                        16 );

	assorted_test_mssearch_set_code_sizes(
	 compressed_data,
	 11 );

	result = assorted_mssearch_get_byte_index_uncompressed_data_size(
	          compressed_data,
	          compressed_data_size,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 12 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          512,
	          compressed_data,
	          compressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          "abckjkaikkkk",
	          12 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        10,
	                        assorted_test_mssearch_offsetbits_bit_stream,
	                        14 );

	result = assorted_mssearch_get_byte_index_uncompressed_data_size(
	          compressed_data,
	          compressed_data_size,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 10 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          512,
	          compressed_data,
	          compressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          "abcdefcdeg",
	          10 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests that the assorted_mssearch_decompress_byte_indexed_compressed_data function returns a specific error
 * Returns 1 if successful or 0 if not
 */
int assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
     uint8_t *compressed_data,
     size_t compressed_data_size,
     size_t uncompressed_data_size,
     int error_domain,
     int error_code )
{
	uint8_t uncompressed_data[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          uncompressed_data_size,
	          compressed_data,
	          compressed_data_size,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the assorted_mssearch_decompress_byte_indexed_compressed_data function with invalid data
 * Returns 1 if successful or 0 if not
 */
int assorted_test_mssearch_decompress_byte_indexed_compressed_data_errors(
     void )
{
	uint8_t compressed_data[ 300 ];
	uint8_t uncompressed_data[ 512 ];

	libcerror_error_t *error      = NULL;
	size_t compressed_data_size   = 0;
	size_t data_offset            = 0;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

	/* Test error cases
	 */
	result = assorted_mssearch_get_byte_index_uncompressed_data_size(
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

	result = assorted_mssearch_get_byte_index_uncompressed_data_size(
	          compressed_data,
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

	result = assorted_mssearch_get_byte_index_uncompressed_data_size(
	          compressed_data,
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

	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        15,
	                        assorted_test_mssearch_match_bit_stream,
	                        12 );

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          NULL,
	          512,
	          compressed_data,
	          compressed_data_size,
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

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          (size_t) SSIZE_MAX + 1,
	          compressed_data,
	          compressed_data_size,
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

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          512,
	          NULL,
	          compressed_data_size,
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

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          512,
	          compressed_data,
	          (size_t) SSIZE_MAX + 1,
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

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          512,
	          compressed_data,
	          1,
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

	/* The uncompressed data is smaller than the stored size
	 */
	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          compressed_data_size,
	          14,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* There is no room for the initial 32 bits of the bit stream
	 */
	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          261,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The stored size is smaller than the data, the match and a literal do not fit
	 */
	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        1,
	                        assorted_test_mssearch_match_bit_stream,
	                        12 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          compressed_data_size,
	          14,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          compressed_data_size,
	          5,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        15,
	                        assorted_test_mssearch_match_bit_stream,
	                        12 );

	/* The code size table is empty
	 */
	for( data_offset = 2;
	     data_offset < 258;
	     data_offset++ )
	{
		compressed_data[ data_offset ] = 0;
	}
	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          compressed_data_size,
	          512,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The code size table is invalid
	 */
	for( data_offset = 2;
	     data_offset < 258;
	     data_offset++ )
	{
		compressed_data[ data_offset ] = 0x11;
	}
	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          compressed_data_size,
	          512,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        3,
	                        assorted_test_mssearch_offset_bit_stream,
	                        6 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          compressed_data_size,
	          512,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        0,
	                        assorted_test_mssearch_short16_bit_stream,
	                        11 );

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          512,
	          compressed_data,
	          compressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* The compressed data is cut off in the additional size bytes and the bit stream
	 */
	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        303,
	                        assorted_test_mssearch_extended16_bit_stream,
	                        11 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          263,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          265,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          266,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        10,
	                        assorted_test_mssearch_offsetbits_bit_stream,
	                        14 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          263,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          265,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          267,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          269,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        34,
	                        assorted_test_mssearch_refill_bit_stream,
	                        11 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          263,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          265,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          266,
	          512,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_mssearch_decompress_byte_indexed_compressed_data_invalid(
	          compressed_data,
	          268,
	          512,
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

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the assorted_mssearch_decompress_byte_indexed_compressed_data function with memset failing
 * Returns 1 if successful or 0 if not
 */
int assorted_test_mssearch_memory_failures(
     void )
{
	uint8_t compressed_data[ 300 ];
	uint8_t uncompressed_data[ 512 ];

	libcerror_error_t *error    = NULL;
	size_t compressed_data_size = 0;
	int result                  = 0;

	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        15,
	                        assorted_test_mssearch_match_bit_stream,
	                        12 );

	assorted_test_memset_attempts_before_fail = 0;

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          512,
	          compressed_data,
	          compressed_data_size,
	          &error );

	if( assorted_test_memset_attempts_before_fail != -1 )
	{
		assorted_test_memset_attempts_before_fail = -1;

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
	assorted_test_memset_attempts_before_fail = -1;

	return( 0 );
}

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

/* Tests the assorted_mssearch_decode function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_mssearch_decode(
     void )
{
	uint8_t uncompressed_data[ 16 ];

	libcerror_error_t *error = NULL;
	size_t data_offset       = 0;
	int result               = 0;

	result = assorted_mssearch_decode(
	          uncompressed_data,
	          16,
	          assorted_test_mssearch_encoded_data,
	          16,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( data_offset = 0;
	     data_offset < 16;
	     data_offset++ )
	{
		ASSORTED_TEST_ASSERT_EQUAL_UINT8(
		 "uncompressed_data[ data_offset ]",
		 uncompressed_data[ data_offset ],
		 (uint8_t) data_offset );
	}
	/* Test error cases
	 */
	result = assorted_mssearch_decode(
	          uncompressed_data,
	          16,
	          NULL,
	          16,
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

	result = assorted_mssearch_decode(
	          uncompressed_data,
	          16,
	          assorted_test_mssearch_encoded_data,
	          (size_t) SSIZE_MAX + 1,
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

	result = assorted_mssearch_decode(
	          uncompressed_data,
	          15,
	          assorted_test_mssearch_encoded_data,
	          16,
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

/* Tests the assorted_mssearch run-length compressed UTF-16 string functions
 * Returns 1 if successful or 0 if not
 */
int assorted_test_mssearch_run_length_compressed_utf16_string(
     void )
{
	uint8_t uncompressed_data[ 16 ];

	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

	result = assorted_mssearch_get_run_length_uncompressed_utf16_string_size(
	          assorted_test_mssearch_run_length_data,
	          9,
	          &uncompressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 8 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_mssearch_decompress_run_length_compressed_utf16_string(
	          uncompressed_data,
	          8,
	          assorted_test_mssearch_run_length_data,
	          9,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          "a\0b\0c\0d\1",
	          8 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = assorted_mssearch_get_run_length_uncompressed_utf16_string_size(
	          assorted_test_mssearch_run_length_cut_data,
	          4,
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

	result = assorted_mssearch_decompress_run_length_compressed_utf16_string(
	          uncompressed_data,
	          4,
	          assorted_test_mssearch_run_length_cut_data,
	          4,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          "a\0b\0",
	          4 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = assorted_mssearch_get_run_length_uncompressed_utf16_string_size(
	          NULL,
	          9,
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

	result = assorted_mssearch_get_run_length_uncompressed_utf16_string_size(
	          assorted_test_mssearch_run_length_data,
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

	result = assorted_mssearch_get_run_length_uncompressed_utf16_string_size(
	          assorted_test_mssearch_run_length_data,
	          9,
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

	result = assorted_mssearch_decompress_run_length_compressed_utf16_string(
	          NULL,
	          8,
	          assorted_test_mssearch_run_length_data,
	          9,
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

	result = assorted_mssearch_decompress_run_length_compressed_utf16_string(
	          uncompressed_data,
	          (size_t) SSIZE_MAX + 1,
	          assorted_test_mssearch_run_length_data,
	          9,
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

	result = assorted_mssearch_decompress_run_length_compressed_utf16_string(
	          uncompressed_data,
	          8,
	          NULL,
	          9,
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

	result = assorted_mssearch_decompress_run_length_compressed_utf16_string(
	          uncompressed_data,
	          8,
	          assorted_test_mssearch_run_length_data,
	          (size_t) SSIZE_MAX + 1,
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

	result = assorted_mssearch_decompress_run_length_compressed_utf16_string(
	          uncompressed_data,
	          7,
	          assorted_test_mssearch_run_length_data,
	          9,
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

/* Bit stream of "abcdefghijab" with code sizes of up to 15 bits
 */
uint8_t assorted_test_mssearch_deep_bit_stream[ 14 ] = {
	0xbd, 0x5b, 0xef, 0xf7, 0xf7, 0xef, 0x80, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Tests the assorted_mssearch_decompress_byte_indexed_compressed_data function with codes of up to 15 bits
 * Returns 1 if successful or 0 if not
 */
int assorted_test_mssearch_decompress_byte_indexed_compressed_data_long_codes(
     void )
{
	uint8_t compressed_data[ 300 ];
	uint8_t uncompressed_data[ 512 ];

	libcerror_error_t *error    = NULL;
	size_t compressed_data_size = 0;
	int result                  = 0;

	/* Codes of up to 10 bits are decoded with a table that also contains codes of up to 15 bits
	 */
	compressed_data_size = assorted_test_mssearch_set_compressed_data(
	                        compressed_data,
	                        12,
	                        assorted_test_mssearch_deep_bit_stream,
	                        14 );

	assorted_test_mssearch_set_code_sizes(
	 compressed_data,
	 15 );

	result = assorted_mssearch_decompress_byte_indexed_compressed_data(
	          uncompressed_data,
	          512,
	          compressed_data,
	          compressed_data_size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          "abcdefghijab",
	          12 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( ASSORTED_TEST_MSSEARCH_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ )

	ASSORTED_TEST_RUN(
	 "assorted_mssearch_decode",
	 assorted_test_mssearch_decode );

	ASSORTED_TEST_RUN(
	 "assorted_mssearch_decompress_byte_indexed_compressed_data",
	 assorted_test_mssearch_decompress_byte_indexed_compressed_data_long_codes );

	ASSORTED_TEST_RUN(
	 "assorted_mssearch_run_length_compressed_utf16_string",
	 assorted_test_mssearch_run_length_compressed_utf16_string );

	ASSORTED_TEST_RUN(
	 "assorted_mssearch_decompress_byte_indexed_compressed_data",
	 assorted_test_mssearch_decompress_byte_indexed_compressed_data_values );

	ASSORTED_TEST_RUN(
	 "assorted_mssearch_decompress_byte_indexed_compressed_data",
	 assorted_test_mssearch_decompress_byte_indexed_compressed_data_errors );

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	ASSORTED_TEST_RUN(
	 "assorted_mssearch_memory_failures",
	 assorted_test_mssearch_memory_failures );

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( __GNUC__ ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) */
}

