/*
 * Decompression handle functions testing program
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
#include "assorted_test_memory.h"
#include "assorted_test_unused.h"

#include "../src/decompression_handle.h"

/* Define to make assorted_test_decompression_handle generate verbose output
#define ASSORTED_TEST_DECOMPRESSION_HANDLE_VERBOSE
 */

#if defined( __GNUC__ )

/* Tests the decompression_handle input and output functions
 * Returns 1 if successful or 0 if not
 */
int assorted_test_decompression_handle_input_and_output(
     void )
{
	libcerror_error_t *error                     = NULL;
	decompression_handle_t *decompression_handle = NULL;
	uint8_t data[ 8 ];
	int result                                   = 0;

	result = decompression_handle_initialize(
	          &decompression_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = decompression_handle_set_input_offset(
	          decompression_handle,
	          _SYSTEM_STRING( "+2" ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "input_offset",
	 (int) decompression_handle->input_offset,
	 2 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = decompression_handle_set_input_size(
	          decompression_handle,
	          _SYSTEM_STRING( "4" ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "input_size",
	 (int) decompression_handle->input_size,
	 4 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = decompression_handle_write_data(
	          decompression_handle,
	          _SYSTEM_STRING( "assorted_test_decompression_handle_file" ),
	          (uint8_t *) "abcdefgh",
	          8,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = decompression_handle_open_input(
	          decompression_handle,
	          _SYSTEM_STRING( "assorted_test_decompression_handle_file" ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = decompression_handle_read_data(
	          decompression_handle,
	          data,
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
	          data,
	          "cdef",
	          4 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = decompression_handle_close_input(
	          decompression_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = decompression_handle_signal_abort(
	          decompression_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 (int) decompression_handle->abort,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = decompression_handle_free(
	          &decompression_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "assorted_test_decompression_handle_file" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( decompression_handle != NULL )
	{
		decompression_handle_free(
		 &decompression_handle,
		 NULL );
	}
	remove(
	 "assorted_test_decompression_handle_file" );

	return( 0 );
}

/* Tests the assorted_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;
	uint64_t value_64bit     = 0;

	result = assorted_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234" ),
	          5,
	          &value_64bit,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 1234 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-1" ),
	          3,
	          &value_64bit,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) UINT64_MAX );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = assorted_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          5,
	          &value_64bit,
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

	result = assorted_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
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

	result = assorted_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1" ),
	          2,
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

	result = assorted_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1x" ),
	          3,
	          &value_64bit,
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

	result = assorted_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012" ),
	          23,
	          &value_64bit,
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

/* Tests the argument checks of the decompression_handle functions
 * Returns 1 if successful or 0 if not
 */
int assorted_test_decompression_handle_invalid_arguments(
     void )
{
	libcerror_error_t *error                     = NULL;
	decompression_handle_t *decompression_handle = NULL;
	uint8_t data[ 8 ];
	int result                                   = 0;

	/* Test error cases
	 */
	result = decompression_handle_initialize(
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

	result = decompression_handle_initialize(
	          &decompression_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = decompression_handle_initialize(
	          &decompression_handle,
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

	result = decompression_handle_set_input_offset(
	          decompression_handle,
	          _SYSTEM_STRING( "x" ),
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

	result = decompression_handle_set_input_size(
	          decompression_handle,
	          _SYSTEM_STRING( "x" ),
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

	result = decompression_handle_open_input(
	          decompression_handle,
	          _SYSTEM_STRING( "assorted_test_missing_file" ),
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

	result = decompression_handle_open_input(
	          decompression_handle,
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

	result = decompression_handle_read_data(
	          decompression_handle,
	          data,
	          4,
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

	result = decompression_handle_free(
	          &decompression_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = decompression_handle_free(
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

	result = decompression_handle_signal_abort(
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

	result = decompression_handle_set_input_offset(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = decompression_handle_set_input_size(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = decompression_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "a" ),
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

	result = decompression_handle_close_input(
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

	result = decompression_handle_read_data(
	          NULL,
	          data,
	          4,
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

	result = decompression_handle_write_data(
	          NULL,
	          _SYSTEM_STRING( "a" ),
	          data,
	          4,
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
	if( decompression_handle != NULL )
	{
		decompression_handle_free(
		 &decompression_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the decompression_handle_initialize function with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int assorted_test_decompression_handle_memory_failures(
     void )
{
	libcerror_error_t *error                     = NULL;
	decompression_handle_t *decompression_handle = NULL;
	int result                                   = 0;
	int test_number                              = 0;

	/* Test every malloc of decompression_handle_initialize failing
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		assorted_test_malloc_attempts_before_fail = test_number;

		result = decompression_handle_initialize(
		          &decompression_handle,
		          &error );

		if( assorted_test_malloc_attempts_before_fail != -1 )
		{
			assorted_test_malloc_attempts_before_fail = -1;

			if( decompression_handle != NULL )
			{
				decompression_handle_free(
				 &decompression_handle,
				 NULL );
			}
		}
		else
		{
			ASSORTED_TEST_ASSERT_IS_NULL(
			 "decompression_handle",
			 decompression_handle );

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
	}
	/* Test the memset of decompression_handle_initialize failing
	 */
	assorted_test_memset_attempts_before_fail = 0;

	result = decompression_handle_initialize(
	          &decompression_handle,
	          &error );

	if( assorted_test_memset_attempts_before_fail != -1 )
	{
		assorted_test_memset_attempts_before_fail = -1;

		if( decompression_handle != NULL )
		{
			decompression_handle_free(
			 &decompression_handle,
			 NULL );
		}
	}
	else
	{
		ASSORTED_TEST_ASSERT_IS_NULL(
		 "decompression_handle",
		 decompression_handle );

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
	assorted_test_memcpy_attempts_before_fail = -1;
	assorted_test_memset_attempts_before_fail = -1;

	if( decompression_handle != NULL )
	{
		decompression_handle_free(
		 &decompression_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_ASSORTED_TEST_MEMORY )

/* Tests the decompression_handle_write_data function with malloc failing
 * Returns 1 if successful or 0 if not
 */
int assorted_test_decompression_handle_write_data_memory_failures(
     void )
{
	libcerror_error_t *error                     = NULL;
	decompression_handle_t *decompression_handle = NULL;
	int result                                   = 0;

	result = decompression_handle_initialize(
	          &decompression_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	assorted_test_malloc_attempts_before_fail = 0;

	result = decompression_handle_write_data(
	          decompression_handle,
	          _SYSTEM_STRING( "assorted_test_decompression_handle_output" ),
	          (uint8_t *) "abcd",
	          4,
	          &error );

	if( assorted_test_malloc_attempts_before_fail != -1 )
	{
		assorted_test_malloc_attempts_before_fail = -1;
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
	result = decompression_handle_free(
	          &decompression_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "assorted_test_decompression_handle_output" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	assorted_test_malloc_attempts_before_fail = -1;

	if( decompression_handle != NULL )
	{
		decompression_handle_free(
		 &decompression_handle,
		 NULL );
	}
	remove(
	 "assorted_test_decompression_handle_output" );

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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( ASSORTED_TEST_DECOMPRESSION_HANDLE_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ )

	ASSORTED_TEST_RUN(
	 "decompression_handle_input_and_output",
	 assorted_test_decompression_handle_input_and_output );

	ASSORTED_TEST_RUN(
	 "assorted_system_string_copy_from_64_bit_in_decimal",
	 assorted_test_system_string_copy_from_64_bit_in_decimal );

	ASSORTED_TEST_RUN(
	 "decompression_handle_invalid_arguments",
	 assorted_test_decompression_handle_invalid_arguments );

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	ASSORTED_TEST_RUN(
	 "decompression_handle_memory_failures",
	 assorted_test_decompression_handle_memory_failures );

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_ASSORTED_TEST_MEMORY )

	ASSORTED_TEST_RUN(
	 "decompression_handle_write_data",
	 assorted_test_decompression_handle_write_data_memory_failures );

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) */

#endif /* defined( __GNUC__ ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) */
}

