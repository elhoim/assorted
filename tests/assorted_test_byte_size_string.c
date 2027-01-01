/*
 * Byte size string functions testing program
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
#include <narrow_string.h>
#include <system_string.h>
#include <file_stream.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "assorted_test_libcerror.h"
#include "assorted_test_libcnotify.h"
#include "assorted_test_macros.h"
#include "assorted_test_unused.h"

#include "../src/byte_size_string.h"

/* Define to make assorted_test_byte_size_string generate verbose output
#define ASSORTED_TEST_BYTE_SIZE_STRING_VERBOSE
 */

#if defined( __GNUC__ )

/* Tests the byte_size_string_create function with a specific size
 * Returns 1 if successful or 0 if not
 */
int assorted_test_byte_size_string_create_value(
     uint64_t size,
     int units,
     const system_character_t *expected_string )
{
	system_character_t string[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	result = byte_size_string_create(
	          string,
	          32,
	          size,
	          units,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          expected_string,
	          system_string_length(
	           expected_string ) + 1 );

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

/* Tests the byte_size_string_create function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_byte_size_string_create(
     void )
{
	system_character_t string[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	result = assorted_test_byte_size_string_create_value(
	          500ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          _SYSTEM_STRING( "500 B" ) );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_create_value(
	          1023ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          _SYSTEM_STRING( "1023 B" ) );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_create_value(
	          1024ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          _SYSTEM_STRING( "1.0 KiB" ) );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_create_value(
	          2047ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          _SYSTEM_STRING( "1.9 KiB" ) );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_create_value(
	          1500000ULL,
	          BYTE_SIZE_STRING_UNIT_MEGABYTE,
	          _SYSTEM_STRING( "1.5 MB" ) );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_create_value(
	          15728640ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          _SYSTEM_STRING( "15 MiB" ) );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_create_value(
	          3221225472ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          _SYSTEM_STRING( "3.0 GiB" ) );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_create_value(
	          2199023255552ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          _SYSTEM_STRING( "2.0 TiB" ) );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_create_value(
	          1125899906842624ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          _SYSTEM_STRING( "1.0 PiB" ) );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_create_value(
	          1152921504606846976ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          _SYSTEM_STRING( "1.0 EiB" ) );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = byte_size_string_create(
	          NULL,
	          32,
	          500,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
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

	result = byte_size_string_create(
	          string,
	          8,
	          500,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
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

	/* The size exceeds the largest supported factor
	 */
	result = byte_size_string_create(
	          string,
	          32,
	          1099511627776ULL,
	          2,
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

/* Tests the byte_size_string_convert function with a specific string
 * Returns 1 if successful or 0 if not
 */
int assorted_test_byte_size_string_convert_value(
     const system_character_t *string,
     uint64_t expected_size )
{
	libcerror_error_t *error = NULL;
	uint64_t size            = 0;
	int result               = 0;

	result = byte_size_string_convert(
	          string,
	          system_string_length(
	           string ),
	          &size,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 expected_size );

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
	return( 0 );
}

/* Tests the byte_size_string_convert function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_byte_size_string_convert(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;
	uint64_t size            = 0;

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "2 MB" ),
	          2000000ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "1.5 GB" ),
	          1500000000ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "3 MiB" ),
	          3145728ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "4 GiB" ),
	          4294967296ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "1 TiB" ),
	          1099511627776ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "1 PiB" ),
	          1125899906842624ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "1 EiB" ),
	          1152921504606846976ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "2 mB" ),
	          2000000ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "3 gB" ),
	          3000000000ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "1 tB" ),
	          1000000000000ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "1 pB" ),
	          1000000000000000ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "1 eB" ),
	          1000000000000000000ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "1.25 MB" ),
	          1250000ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "5 B" ),
	          5ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "12" ),
	          12ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "0 ZB" ),
	          0ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "0 zB" ),
	          0ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "0 YB" ),
	          0ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "0 yB" ),
	          0ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "12 MB" ),
	          12000000ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* More than 2 digits after the separator are ignored
	 */
	result = assorted_test_byte_size_string_convert_value(
	          _SYSTEM_STRING( "1.255 MB" ),
	          1250000ULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = byte_size_string_convert(
	          NULL,
	          4,
	          &size,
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

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 MB" ),
	          4,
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

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 Mx" ),
	          4,
	          &size,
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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( ASSORTED_TEST_BYTE_SIZE_STRING_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ )

	ASSORTED_TEST_RUN(
	 "byte_size_string_create",
	 assorted_test_byte_size_string_create );

	ASSORTED_TEST_RUN(
	 "byte_size_string_convert",
	 assorted_test_byte_size_string_convert );

#endif /* defined( __GNUC__ ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) */
}

