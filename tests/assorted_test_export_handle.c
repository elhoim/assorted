/*
 * Export handle functions testing program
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

#include "../src/unacommon.h"
#include "../src/unaexport_handle.h"
#include "../src/unainput.h"

/* Define to make assorted_test_export_handle generate verbose output
#define ASSORTED_TEST_EXPORT_HANDLE_VERBOSE
 */

#if defined( __GNUC__ )

/* Tests the export_handle functions that set and check values
 * Returns 1 if successful or 0 if not
 */
int assorted_test_export_handle_values(
     void )
{
	libcerror_error_t *error       = NULL;
	export_handle_t *export_handle = NULL;
	int result                     = 0;

	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 (int) export_handle->abort,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "a" ),
	          &( export_handle->source_filename ),
	          &( export_handle->source_filename_size ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "source_filename_size",
	 export_handle->source_filename_size,
	 (size_t) 2 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "bc" ),
	          &( export_handle->source_filename ),
	          &( export_handle->source_filename_size ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_EQUAL_SIZE(
	 "source_filename_size",
	 export_handle->source_filename_size,
	 (size_t) 3 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_input_format(
	          export_handle,
	          _SYSTEM_STRING( "auto-detect" ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The base encoding values cannot be set in text encoding mode
	 */
	result = export_handle_set_encoding(
	          export_handle,
	          _SYSTEM_STRING( "base64" ),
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

	result = export_handle_set_encoding_mode(
	          export_handle,
	          _SYSTEM_STRING( "decode" ),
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

	result = export_handle_free(
	          &export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_BASE_ENCODING,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The text encoding values cannot be set in base encoding mode
	 */
	result = export_handle_set_input_format(
	          export_handle,
	          _SYSTEM_STRING( "utf8" ),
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

	result = export_handle_set_output_format(
	          export_handle,
	          _SYSTEM_STRING( "utf8" ),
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

	result = export_handle_set_newline_conversion(
	          export_handle,
	          _SYSTEM_STRING( "lf" ),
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

	result = export_handle_set_byte_stream_codepage(
	          export_handle,
	          _SYSTEM_STRING( "ascii" ),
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

	result = export_handle_free(
	          &export_handle,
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
	result = export_handle_initialize(
	          NULL,
	          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING,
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

	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING,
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

	result = export_handle_set_string(
	          export_handle,
	          NULL,
	          &( export_handle->source_filename ),
	          &( export_handle->source_filename_size ),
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

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "a" ),
	          NULL,
	          &( export_handle->source_filename_size ),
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

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "a" ),
	          &( export_handle->source_filename ),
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

	result = export_handle_open_input(
	          export_handle,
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

	result = export_handle_open_output(
	          export_handle,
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

	result = export_handle_free(
	          &export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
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

	result = export_handle_signal_abort(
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

	result = export_handle_open_input(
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

	result = export_handle_open_output(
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

	result = export_handle_close(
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

	result = export_handle_set_string(
	          NULL,
	          _SYSTEM_STRING( "a" ),
	          NULL,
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

	result = export_handle_export_input(
	          NULL,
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

	result = export_handle_export_base_encoded_input(
	          NULL,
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

	result = export_handle_export_text_encoded_input(
	          NULL,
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

	result = export_handle_print_parameters(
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

	result = export_handle_set_encoding(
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

	result = export_handle_set_encoding_mode(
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

	result = export_handle_set_input_format(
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

	result = export_handle_set_output_format(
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

	result = export_handle_set_newline_conversion(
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

	result = export_handle_set_byte_stream_codepage(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle functions with unsupported values
 * Returns 1 if successful or 0 if not
 */
int assorted_test_export_handle_unsupported_values(
     void )
{
	libcerror_error_t *error       = NULL;
	export_handle_t *export_handle = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          0xff,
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

	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_base_encoded_input(
	          export_handle,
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

	/* An unsupported input format, output format and newline conversion
	 */
	export_handle->text_input_format = 0xff;

	result = export_handle_export_text_encoded_input(
	          export_handle,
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

	export_handle->text_input_format = UNACOMMON_FORMAT_UTF8;

	export_handle->text_output_format = 0xff;

	result = export_handle_export_text_encoded_input(
	          export_handle,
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

	export_handle->text_output_format = UNACOMMON_FORMAT_UTF8;

	export_handle->text_newline_conversion = 0xff;

	result = export_handle_export_text_encoded_input(
	          export_handle,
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

	result = export_handle_free(
	          &export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_BASE_ENCODING,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_text_encoded_input(
	          export_handle,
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

	/* An unsupported encoding mode and encoding
	 */
	export_handle->base_encoding_mode = 0xff;

	result = export_handle_export_base_encoded_input(
	          export_handle,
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

	export_handle->base_encoding_mode = UNACOMMON_ENCODING_MODE_ENCODE;
	export_handle->base_encoding      = 0xff;

	result = export_handle_export_base_encoded_input(
	          export_handle,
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

	result = export_handle_free(
	          &export_handle,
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the export_handle functions with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int assorted_test_export_handle_memory_failures(
     void )
{
	libcerror_error_t *error       = NULL;
	export_handle_t *export_handle = NULL;
	int result                     = 0;
	int test_number                = 0;

	/* Test every malloc of export_handle_initialize failing
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		assorted_test_malloc_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING,
		          &error );

		if( assorted_test_malloc_attempts_before_fail != -1 )
		{
			assorted_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
				 NULL );
			}
		}
		else
		{
			ASSORTED_TEST_ASSERT_IS_NULL(
			 "export_handle",
			 export_handle );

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
	/* Test the memset of export_handle_initialize failing
	 */
	assorted_test_memset_attempts_before_fail = 0;

	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING,
	          &error );

	if( assorted_test_memset_attempts_before_fail != -1 )
	{
		assorted_test_memset_attempts_before_fail = -1;

		if( export_handle != NULL )
		{
			export_handle_free(
			 &export_handle,
			 NULL );
		}
	}
	else
	{
		ASSORTED_TEST_ASSERT_IS_NULL(
		 "export_handle",
		 export_handle );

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

	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	assorted_test_malloc_attempts_before_fail = 0;

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "name" ),
	          &( export_handle->source_filename ),
	          &( export_handle->source_filename_size ),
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

	assorted_test_memcpy_attempts_before_fail = 0;

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "name" ),
	          &( export_handle->source_filename ),
	          &( export_handle->source_filename_size ),
	          &error );

	if( assorted_test_memcpy_attempts_before_fail != -1 )
	{
		assorted_test_memcpy_attempts_before_fail = -1;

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

	result = export_handle_free(
	          &export_handle,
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
	assorted_test_malloc_attempts_before_fail = -1;
	assorted_test_memcpy_attempts_before_fail = -1;
	assorted_test_memset_attempts_before_fail = -1;

	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

/* Tests the argument checks of the unainput functions
 * Returns 1 if successful or 0 if not
 */
int assorted_test_unainput_invalid_arguments(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t value            = 0;
	int result               = 0;

	/* Test error cases
	 */
	result = unainput_determine_encoding(
	          NULL,
	          &value,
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

	result = unainput_determine_encoding(
	          _SYSTEM_STRING( "a" ),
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

	result = unainput_determine_encoding_mode(
	          NULL,
	          &value,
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

	result = unainput_determine_encoding_mode(
	          _SYSTEM_STRING( "a" ),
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

	result = unainput_determine_format(
	          NULL,
	          &value,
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

	result = unainput_determine_format(
	          _SYSTEM_STRING( "a" ),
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

	result = unainput_determine_newline_conversion(
	          NULL,
	          &value,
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

	result = unainput_determine_newline_conversion(
	          _SYSTEM_STRING( "a" ),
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
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Writes the source file of an export test
 * Returns 1 if successful or 0 if not
 */
int assorted_test_export_handle_write_source_file(
     const char *data,
     size_t data_size )
{
	FILE *stream      = NULL;
	size_t write_size = 0;

	stream = file_stream_open(
	          "assorted_test_export_handle_source",
	          FILE_STREAM_BINARY_OPEN_WRITE );

	if( stream == NULL )
	{
		return( 0 );
	}
	write_size = file_stream_write(
	              stream,
	              data,
	              data_size );

	if( ( file_stream_close(
	       stream ) != 0 )
	 || ( write_size != data_size ) )
	{
		return( 0 );
	}
	return( 1 );
}

/* Compares the destination file of an export test with the expected data
 * Returns 1 if equal or 0 if not
 */
int assorted_test_export_handle_compare_destination_file(
     const char *data,
     size_t data_size )
{
	uint8_t file_data[ 64 ];

	FILE *stream     = NULL;
	size_t read_size = 0;

	stream = file_stream_open(
	          "assorted_test_export_handle_destination",
	          FILE_STREAM_BINARY_OPEN_READ );

	if( stream == NULL )
	{
		return( 0 );
	}
	read_size = file_stream_read(
	             stream,
	             file_data,
	             64 );

	file_stream_close(
	 stream );

	if( ( read_size != data_size )
	 || ( memory_compare(
	       file_data,
	       data,
	       data_size ) != 0 ) )
	{
		return( 0 );
	}
	return( 1 );
}

/* Creates an export handle with an open source and destination file
 * Returns 1 if successful or 0 if not
 */
int assorted_test_export_handle_initialize_and_open(
     export_handle_t **export_handle,
     uint8_t mode )
{
	libcerror_error_t *error            = NULL;
	export_handle_t *safe_export_handle = NULL;
	int result                          = 0;

	result = export_handle_initialize(
	          &safe_export_handle,
	          mode,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_string(
	          safe_export_handle,
	          _SYSTEM_STRING( "assorted_test_export_handle_source" ),
	          &( safe_export_handle->source_filename ),
	          &( safe_export_handle->source_filename_size ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_string(
	          safe_export_handle,
	          _SYSTEM_STRING( "assorted_test_export_handle_destination" ),
	          &( safe_export_handle->destination_filename ),
	          &( safe_export_handle->destination_filename_size ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_open_input(
	          safe_export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_open_output(
	          safe_export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	*export_handle = safe_export_handle;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( safe_export_handle != NULL )
	{
		export_handle_free(
		 &safe_export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_input function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_export_handle_export_input(
     void )
{
	libcerror_error_t *error       = NULL;
	export_handle_t *export_handle = NULL;
	int result                     = 0;

	result = assorted_test_export_handle_write_source_file(
	          "abc\n",
	          4 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_export_handle_initialize_and_open(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_input(
	          export_handle,
	          0,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_close(
	          export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_test_export_handle_compare_destination_file(
	          "\xef\xbb\xbf" "abc\n",
	          7 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_export_handle_initialize_and_open(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_BASE_ENCODING );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_input(
	          export_handle,
	          0,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_close(
	          export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_test_export_handle_compare_destination_file(
	          "YWJjCg==\n",
	          9 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "assorted_test_export_handle_source" );
	remove(
	 "assorted_test_export_handle_destination" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	remove(
	 "assorted_test_export_handle_source" );
	remove(
	 "assorted_test_export_handle_destination" );

	return( 0 );
}

/* Tests the export_handle_export_input function with files that are not open
 * Returns 1 if successful or 0 if not
 */
int assorted_test_export_handle_export_input_errors(
     void )
{
	libcerror_error_t *error       = NULL;
	export_handle_t *export_handle = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = assorted_test_export_handle_write_source_file(
	          "abc\n",
	          4 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The source file is not open
	 */
	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_input(
	          export_handle,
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

	result = export_handle_free(
	          &export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The destination file is not open
	 */
	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "assorted_test_export_handle_source" ),
	          &( export_handle->source_filename ),
	          &( export_handle->source_filename_size ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_open_input(
	          export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_input(
	          export_handle,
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

	result = export_handle_free(
	          &export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The source file is not open
	 */
	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_BASE_ENCODING,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_input(
	          export_handle,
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

	result = export_handle_free(
	          &export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The destination file is not open
	 */
	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_BASE_ENCODING,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "assorted_test_export_handle_source" ),
	          &( export_handle->source_filename ),
	          &( export_handle->source_filename_size ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_open_input(
	          export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_input(
	          export_handle,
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

	result = export_handle_free(
	          &export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The conversion values are missing
	 */
	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_newline_conversion(
	          export_handle,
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

	result = export_handle_free(
	          &export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "assorted_test_export_handle_source" );
	remove(
	 "assorted_test_export_handle_destination" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	remove(
	 "assorted_test_export_handle_source" );
	remove(
	 "assorted_test_export_handle_destination" );

	return( 0 );
}

/* Tests the export_handle_print_parameters function with missing values
 * Returns 1 if successful or 0 if not
 */
int assorted_test_export_handle_print_parameters(
     void )
{
	libcerror_error_t *error       = NULL;
	export_handle_t *export_handle = NULL;
	int result                     = 0;

	result = export_handle_initialize(
	          &export_handle,
	          UNAEXPORT_HANDLE_MODE_TEXT_ENCODING,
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
	result = export_handle_print_parameters(
	          export_handle,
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

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "assorted_test_export_handle_source" ),
	          &( export_handle->source_filename ),
	          &( export_handle->source_filename_size ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_print_parameters(
	          export_handle,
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

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "assorted_test_export_handle_destination" ),
	          &( export_handle->destination_filename ),
	          &( export_handle->destination_filename_size ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	export_handle->mode = 0xff;

	result = export_handle_print_parameters(
	          export_handle,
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

	export_handle->mode          = UNAEXPORT_HANDLE_MODE_TEXT_ENCODING;
	export_handle->notify_stream = NULL;

	result = export_handle_print_parameters(
	          export_handle,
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

	result = export_handle_free(
	          &export_handle,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* A stream of NULL is ignored
	 */
	export_handle_codepage_fprint(
	 NULL,
	 LIBUNA_CODEPAGE_ASCII );

	export_handle_codepages_fprint(
	 NULL );

	export_handle_format_fprint(
	 NULL,
	 UNACOMMON_FORMAT_UTF8 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the export_handle_export_input function with malloc failing
 * Returns 1 if successful or 0 if not
 */
int assorted_test_export_handle_export_input_memory_failures(
     void )
{
	uint8_t modes[ 2 ]             = { UNAEXPORT_HANDLE_MODE_BASE_ENCODING, UNAEXPORT_HANDLE_MODE_TEXT_ENCODING };

	libcerror_error_t *error       = NULL;
	export_handle_t *export_handle = NULL;
	int result                     = 0;
	int fail_count                 = 0;
	int mode_index                 = 0;
	int test_number                = 0;

	result = assorted_test_export_handle_write_source_file(
	          "abc\n",
	          4 );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test every memory allocation of export_handle_export_input failing
	 */
	for( mode_index = 0;
	     mode_index < 2;
	     mode_index++ )
	{
		for( test_number = 0;
		     test_number < 32;
		     test_number++ )
		{
			result = assorted_test_export_handle_initialize_and_open(
			          &export_handle,
			          modes[ mode_index ] );

			ASSORTED_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			assorted_test_malloc_attempts_before_fail = test_number;

			result = export_handle_export_input(
			          export_handle,
			          0,
			          &error );

			fail_count = assorted_test_malloc_attempts_before_fail;

			assorted_test_malloc_attempts_before_fail = -1;

			if( fail_count == -1 )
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
			result = export_handle_free(
			          &export_handle,
			          &error );

			ASSORTED_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			ASSORTED_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			/* Fewer allocations than test_number were made
			 */
			if( fail_count != -1 )
			{
				break;
			}
		}
	}
	remove(
	 "assorted_test_export_handle_source" );
	remove(
	 "assorted_test_export_handle_destination" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	assorted_test_malloc_attempts_before_fail = -1;

	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	remove(
	 "assorted_test_export_handle_source" );
	remove(
	 "assorted_test_export_handle_destination" );

	return( 0 );
}

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( ASSORTED_TEST_EXPORT_HANDLE_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ )

	ASSORTED_TEST_RUN(
	 "export_handle_values",
	 assorted_test_export_handle_values );

	ASSORTED_TEST_RUN(
	 "export_handle_export_input",
	 assorted_test_export_handle_export_input );

	ASSORTED_TEST_RUN(
	 "export_handle_export_input",
	 assorted_test_export_handle_export_input_errors );

	ASSORTED_TEST_RUN(
	 "export_handle_print_parameters",
	 assorted_test_export_handle_print_parameters );

	ASSORTED_TEST_RUN(
	 "unainput_determine",
	 assorted_test_unainput_invalid_arguments );

	ASSORTED_TEST_RUN(
	 "export_handle_export_input",
	 assorted_test_export_handle_unsupported_values );

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	ASSORTED_TEST_RUN(
	 "export_handle_memory_failures",
	 assorted_test_export_handle_memory_failures );

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	ASSORTED_TEST_RUN(
	 "export_handle_export_input",
	 assorted_test_export_handle_export_input_memory_failures );

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( __GNUC__ ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) */
}

