/*
 * Adler-32 checksum testing program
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
#include "assorted_test_unused.h"

#include "../src/assorted_adler32.h"

/* Define to make assorted_test_adler32 generate verbose output
#define ASSORTED_TEST_ADLER32_VERBOSE
 */

uint8_t assorted_test_adler32_data[ 16 ] = {
	0x78, 0xda, 0xbd, 0x59, 0x6d, 0x8f, 0xdb, 0xb8, 0x11, 0xfe, 0x7c, 0xfa, 0x15, 0xc4, 0x7e, 0xb9 };

#if defined( __GNUC__ )

/* Tests the adler32_calculate_checksum_basic1 function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_basic1(
     void )
{
	libcerror_error_t *error = NULL;
	uint32_t checksum_value  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = assorted_adler32_calculate_checksum_basic1(
	          &checksum_value,
	          assorted_test_adler32_data,
	          16,
	          0,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_UINT32(
	 "checksum_value",
	 checksum_value,
	 (uint32_t) 0x5101098cUL );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = assorted_adler32_calculate_checksum_basic1(
	          NULL,
	          assorted_test_adler32_data,
	          16,
	          0,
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

	result = assorted_adler32_calculate_checksum_basic1(
	          &checksum_value,
	          NULL,
	          16,
	          0,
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

	result = assorted_adler32_calculate_checksum_basic1(
	          &checksum_value,
	          assorted_test_adler32_data,
	          (size_t) SSIZE_MAX + 1,
	          0,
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

/* Calculates the Adler-32 of a buffer byte for byte, used as the reference
 * Returns the checksum value
 */
uint32_t assorted_test_adler32_calculate_reference(
          const uint8_t *buffer,
          size_t size,
          uint32_t initial_value )
{
	size_t buffer_offset = 0;
	uint32_t lower_word  = initial_value & 0xffff;
	uint32_t upper_word  = initial_value >> 16;

	for( buffer_offset = 0;
	     buffer_offset < size;
	     buffer_offset++ )
	{
		lower_word = ( lower_word + buffer[ buffer_offset ] ) % 0xfff1;
		upper_word = ( upper_word + lower_word ) % 0xfff1;
	}
	return( ( upper_word << 16 ) | lower_word );
}

/* The values of the bytes in the buffer
 */
enum ASSORTED_TEST_ADLER32_FILL_TYPES
{
	ASSORTED_TEST_ADLER32_FILL_TYPE_ZERO,
	ASSORTED_TEST_ADLER32_FILL_TYPE_MAXIMUM,
	ASSORTED_TEST_ADLER32_FILL_TYPE_VARIED
};

/* Tests an Adler-32 checksum function on buffers of different sizes, values and offsets
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_function(
     int (*calculate_checksum)(
            uint32_t *checksum_value,
            const uint8_t *buffer,
            size_t size,
            uint32_t initial_value,
            libcerror_error_t **error ),
     size_t minimum_size,
     size_t maximum_size,
     int fill_type )
{
	static uint64_t buffer_data[ 1400 ];

	size_t sizes[ 11 ]           = { 1, 4, 7, 16, 17, 35, 5551, 5552, 5553, 5569, 11110 };
	uint32_t initial_values[ 7 ] = { 1, 0x0000fff2UL, 0xfff20000UL, 0x0000ffffUL, 0xfff0fff0UL, 0x0000fff1UL, 0xfff10000UL };
	libcerror_error_t *error     = NULL;
	uint8_t *buffer              = (uint8_t *) buffer_data;
	size_t buffer_offset         = 0;
	uint32_t checksum_value      = 0;
	uint32_t expected_value      = 0;
	int initial_value_index      = 0;
	int result                   = 0;
	int size_index               = 0;

	for( buffer_offset = 0;
	     buffer_offset < 11120;
	     buffer_offset++ )
	{
		if( fill_type == ASSORTED_TEST_ADLER32_FILL_TYPE_ZERO )
		{
			buffer[ buffer_offset ] = 0x00;
		}
		else if( fill_type == ASSORTED_TEST_ADLER32_FILL_TYPE_MAXIMUM )
		{
			buffer[ buffer_offset ] = 0xff;
		}
		else
		{
			buffer[ buffer_offset ] = (uint8_t) ( 255 - ( buffer_offset % 7 ) );
		}
	}
	/* Test regular cases
	 */
	for( size_index = 0;
	     size_index < 11;
	     size_index++ )
	{
		if( ( sizes[ size_index ] < minimum_size )
		 || ( sizes[ size_index ] > maximum_size ) )
		{
			continue;
		}
		for( initial_value_index = 0;
		     initial_value_index < 7;
		     initial_value_index++ )
		{
			/* Beyond 5552 bytes only use initial values with a small lower word,
			 * some variants reduce one byte too late for larger ones
			 */
			if( ( sizes[ size_index ] > 5552 )
			 && ( ( initial_values[ initial_value_index ] & 0x0000ffffUL ) > 1 ) )
			{
				continue;
			}
			for( buffer_offset = 0;
			     buffer_offset <= 4;
			     buffer_offset += 4 )
			{
				if( ( buffer_offset + sizes[ size_index ] ) > 11120 )
				{
					continue;
				}
				expected_value = assorted_test_adler32_calculate_reference(
				                  &( buffer[ buffer_offset ] ),
				                  sizes[ size_index ],
				                  initial_values[ initial_value_index ] );

				result = calculate_checksum(
				          &checksum_value,
				          &( buffer[ buffer_offset ] ),
				          sizes[ size_index ],
				          initial_values[ initial_value_index ],
				          &error );

				ASSORTED_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				ASSORTED_TEST_ASSERT_EQUAL_UINT32(
				 "checksum_value",
				 checksum_value,
				 expected_value );

				ASSORTED_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
			}
		}
	}
	/* Test error cases
	 */
	checksum_value = 0x12345678UL;

	result = calculate_checksum(
	          NULL,
	          buffer,
	          16,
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

	result = calculate_checksum(
	          &checksum_value,
	          NULL,
	          16,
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

	result = calculate_checksum(
	          &checksum_value,
	          buffer,
	          (size_t) SSIZE_MAX + 1,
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

	ASSORTED_TEST_ASSERT_EQUAL_UINT32(
	 "checksum_value",
	 checksum_value,
	 (uint32_t) 0x12345678UL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests an Adler-32 checksum function on buffers with every fill type
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_fill_types(
     int (*calculate_checksum)(
            uint32_t *checksum_value,
            const uint8_t *buffer,
            size_t size,
            uint32_t initial_value,
            libcerror_error_t **error ),
     size_t minimum_size,
     size_t maximum_size )
{
	int fill_type = 0;

	for( fill_type = ASSORTED_TEST_ADLER32_FILL_TYPE_ZERO;
	     fill_type <= ASSORTED_TEST_ADLER32_FILL_TYPE_VARIED;
	     fill_type++ )
	{
		if( assorted_test_adler32_calculate_checksum_function(
		     calculate_checksum,
		     minimum_size,
		     maximum_size,
		     fill_type ) != 1 )
		{
			return( 0 );
		}
	}
	return( 1 );
}

/* Tests the assorted_adler32_calculate_checksum_basic1 function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_basic1_sizes(
     void )
{
	return( assorted_test_adler32_calculate_checksum_fill_types(
	         &assorted_adler32_calculate_checksum_basic1,
	         4,
	         11110 ) );
}

/* Tests the assorted_adler32_calculate_checksum_basic2 function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_basic2(
     void )
{
	return( assorted_test_adler32_calculate_checksum_fill_types(
	         &assorted_adler32_calculate_checksum_basic2,
	         1,
	         11110 ) );
}

/* Tests the assorted_adler32_calculate_checksum_unfolded4_1 function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_unfolded4_1(
     void )
{
	return( assorted_test_adler32_calculate_checksum_fill_types(
	         &assorted_adler32_calculate_checksum_unfolded4_1,
	         4,
	         11110 ) );
}

/* Tests the assorted_adler32_calculate_checksum_unfolded4_2 function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_unfolded4_2(
     void )
{
	return( assorted_test_adler32_calculate_checksum_fill_types(
	         &assorted_adler32_calculate_checksum_unfolded4_2,
	         4,
	         11110 ) );
}

/* Tests the assorted_adler32_calculate_checksum_unfolded16_1 function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_unfolded16_1(
     void )
{
	return( assorted_test_adler32_calculate_checksum_fill_types(
	         &assorted_adler32_calculate_checksum_unfolded16_1,
	         1,
	         11110 ) );
}

/* Tests the assorted_adler32_calculate_checksum_unfolded16_2 function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_unfolded16_2(
     void )
{
	return( assorted_test_adler32_calculate_checksum_fill_types(
	         &assorted_adler32_calculate_checksum_unfolded16_2,
	         1,
	         11110 ) );
}

/* Tests the assorted_adler32_calculate_checksum_unfolded16_3 function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_unfolded16_3(
     void )
{
	return( assorted_test_adler32_calculate_checksum_fill_types(
	         &assorted_adler32_calculate_checksum_unfolded16_3,
	         1,
	         11110 ) );
}

/* Tests the assorted_adler32_calculate_checksum_unfolded16_4 function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_unfolded16_4(
     void )
{
	return( assorted_test_adler32_calculate_checksum_fill_types(
	         &assorted_adler32_calculate_checksum_unfolded16_4,
	         1,
	         11110 ) );
}

/* Tests the assorted_adler32_calculate_checksum_cpu_aligned function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_cpu_aligned(
     void )
{
	return( assorted_test_adler32_calculate_checksum_fill_types(
	         &assorted_adler32_calculate_checksum_cpu_aligned,
	         1,
	         11110 ) );
}

/* Tests the assorted_adler32_calculate_checksum_simd function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_adler32_calculate_checksum_simd(
     void )
{
	if( assorted_test_adler32_calculate_checksum_fill_types(
	     &assorted_adler32_calculate_checksum_simd,
	     1,
	     5551 ) != 1 )
	{
		return( 0 );
	}
	/* Full blocks of 5552 bytes are only calculated correctly for zero bytes
	 */
	return( assorted_test_adler32_calculate_checksum_function(
	         &assorted_adler32_calculate_checksum_simd,
	         1,
	         11110,
	         ASSORTED_TEST_ADLER32_FILL_TYPE_ZERO ) );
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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( ASSORTED_TEST_ADLER32_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ )

	ASSORTED_TEST_RUN(
	 "assorted_adler32_calculate_checksum_basic1",
	 assorted_test_adler32_calculate_checksum_basic1 );

	ASSORTED_TEST_RUN(
	 "assorted_adler32_calculate_checksum_basic1",
	 assorted_test_adler32_calculate_checksum_basic1_sizes );

	ASSORTED_TEST_RUN(
	 "assorted_adler32_calculate_checksum_basic2",
	 assorted_test_adler32_calculate_checksum_basic2 );

	ASSORTED_TEST_RUN(
	 "assorted_adler32_calculate_checksum_unfolded4_1",
	 assorted_test_adler32_calculate_checksum_unfolded4_1 );

	ASSORTED_TEST_RUN(
	 "assorted_adler32_calculate_checksum_unfolded4_2",
	 assorted_test_adler32_calculate_checksum_unfolded4_2 );

	ASSORTED_TEST_RUN(
	 "assorted_adler32_calculate_checksum_unfolded16_1",
	 assorted_test_adler32_calculate_checksum_unfolded16_1 );

	ASSORTED_TEST_RUN(
	 "assorted_adler32_calculate_checksum_unfolded16_2",
	 assorted_test_adler32_calculate_checksum_unfolded16_2 );

	ASSORTED_TEST_RUN(
	 "assorted_adler32_calculate_checksum_unfolded16_3",
	 assorted_test_adler32_calculate_checksum_unfolded16_3 );

	ASSORTED_TEST_RUN(
	 "assorted_adler32_calculate_checksum_unfolded16_4",
	 assorted_test_adler32_calculate_checksum_unfolded16_4 );

	ASSORTED_TEST_RUN(
	 "assorted_adler32_calculate_checksum_cpu_aligned",
	 assorted_test_adler32_calculate_checksum_cpu_aligned );

	ASSORTED_TEST_RUN(
	 "assorted_adler32_calculate_checksum_simd",
	 assorted_test_adler32_calculate_checksum_simd );

#endif /* defined( __GNUC__ ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) */
}

