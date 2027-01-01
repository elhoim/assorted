/*
 * Process status functions testing program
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

#include "../src/assorted_libcdatetime.h"
#include "../src/process_status.h"

/* Define to make assorted_test_process_status generate verbose output
#define ASSORTED_TEST_PROCESS_STATUS_VERBOSE
 */

#if defined( __GNUC__ )

/* Determines if the data written to the stream contains a string
 * Returns 1 if successful or 0 if not
 */
int assorted_test_process_status_stream_contains(
     FILE *stream,
     const char *string )
{
	char data[ 4096 ];

	size_t data_size   = 0;
	size_t data_offset = 0;
	size_t string_length = narrow_string_length(
	                        string );

	rewind(
	 stream );

	data_size = fread(
	             data,
	             1,
	             4096,
	             stream );

	fseek(
	 stream,
	 0,
	 SEEK_END );

	for( data_offset = 0;
	     ( data_offset + string_length ) <= data_size;
	     data_offset++ )
	{
		if( memory_compare(
		     &( data[ data_offset ] ),
		     string,
		     string_length ) == 0 )
		{
			return( 1 );
		}
	}
	return( 0 );
}

/* Tests the process_status start, update and stop functions
 * Returns 1 if successful or 0 if not
 */
int assorted_test_process_status_start_update_stop(
     void )
{
	libcerror_error_t *error         = NULL;
	process_status_t *process_status = NULL;
	FILE *stream                     = NULL;
	long stream_offset               = 0;
	int result                       = 0;

	stream = file_stream_open(
	          "assorted_test_process_status_stream",
	          "w+b" );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "Export" ),
	          _SYSTEM_STRING( "exported" ),
	          _SYSTEM_STRING( "Exported" ),
	          stream,
	          1,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = process_status_start(
	          process_status,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          "Export started at: " );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_update(
	          process_status,
	          1048576,
	          4194304,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          "Status: at 25%." );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          "exported 1.0 MiB (1048576 bytes) of total 4.0 MiB (4194304 bytes)." );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_update_unknown_total(
	          process_status,
	          2048,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = process_status_stop(
	          process_status,
	          4096,
	          PROCESS_STATUS_ABORTED,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          "Export aborted at: " );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_stop(
	          process_status,
	          4096,
	          PROCESS_STATUS_FAILED,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          "Export failed at: " );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_stop(
	          process_status,
	          4096,
	          PROCESS_STATUS_COMPLETED,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          "Export completed at: " );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          "Exported: 4.0 KiB (4096 bytes) in " );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_free(
	          &process_status,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Without printing status information nothing is written
	 */
	stream_offset = ftell(
	                 stream );

	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "Export" ),
	          _SYSTEM_STRING( "exported" ),
	          _SYSTEM_STRING( "Exported" ),
	          stream,
	          0,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = process_status_update(
	          process_status,
	          1,
	          2,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = process_status_update_unknown_total(
	          process_status,
	          1,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = process_status_stop(
	          process_status,
	          1,
	          PROCESS_STATUS_COMPLETED,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "ftell",
	 (int) ftell( stream ),
	 (int) stream_offset );

	result = process_status_free(
	          &process_status,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          stream );

	stream = NULL;

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "assorted_test_process_status_stream" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( process_status != NULL )
	{
		process_status_free(
		 &process_status,
		 NULL );
	}
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	remove(
	 "assorted_test_process_status_stream" );

	return( 0 );
}

/* Tests the process_status_update_unknown_total function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_process_status_update_unknown_total(
     void )
{
	libcerror_error_t *error         = NULL;
	process_status_t *process_status = NULL;
	FILE *stream                     = NULL;
	int result                       = 0;

	stream = file_stream_open(
	          "assorted_test_process_status_stream",
	          "w+b" );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "Export" ),
	          _SYSTEM_STRING( "exported" ),
	          _SYSTEM_STRING( "Exported" ),
	          stream,
	          1,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = process_status_update_unknown_total(
	          process_status,
	          2048,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          "Status: exported 2.0 KiB (2048 bytes)" );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_free(
	          &process_status,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          stream );

	stream = NULL;

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "assorted_test_process_status_stream" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( process_status != NULL )
	{
		process_status_free(
		 &process_status,
		 NULL );
	}
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	remove(
	 "assorted_test_process_status_stream" );

	return( 0 );
}

/* Tests the process_status print functions
 * Returns 1 if successful or 0 if not
 */
int assorted_test_process_status_fprint(
     void )
{
	FILE *stream = NULL;
	int result   = 0;

	stream = file_stream_open(
	          "assorted_test_process_status_stream",
	          "w+b" );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	process_status_timestamp_fprint(
	 stream,
	 5 );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          " in 5 second(s)" );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	process_status_timestamp_fprint(
	 stream,
	 65 );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          " in 1 minute(s) and 5 second(s)" );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	process_status_timestamp_fprint(
	 stream,
	 3665 );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          " in 1 hour(s), 1 minute(s) and 5 second(s)" );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	process_status_timestamp_fprint(
	 stream,
	 90065 );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          " in 1 day(s), 1 hour(s), 1 minute(s) and 5 second(s)" );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	process_status_bytes_fprint(
	 stream,
	 100 );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          " 100 bytes" );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	process_status_bytes_per_second_fprint(
	 stream,
	 4096,
	 2 );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          " with 2.0 KiB/s (2048 bytes/second)" );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	process_status_bytes_per_second_fprint(
	 stream,
	 100,
	 1 );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          " with 100 bytes/second" );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A stream of NULL is ignored
	 */
	process_status_timestamp_fprint(
	 NULL,
	 5 );

	process_status_bytes_fprint(
	 NULL,
	 5 );

	process_status_bytes_per_second_fprint(
	 NULL,
	 5,
	 1 );

	result = file_stream_close(
	          stream );

	stream = NULL;

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "assorted_test_process_status_stream" );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	remove(
	 "assorted_test_process_status_stream" );

	return( 0 );
}

/* Tests the argument checks of the process_status functions
 * Returns 1 if successful or 0 if not
 */
int assorted_test_process_status_invalid_arguments(
     void )
{
	libcerror_error_t *error         = NULL;
	process_status_t *process_status = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = process_status_initialize(
	          NULL,
	          _SYSTEM_STRING( "a" ),
	          _SYSTEM_STRING( "b" ),
	          _SYSTEM_STRING( "c" ),
	          NULL,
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

	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "Export" ),
	          _SYSTEM_STRING( "exported" ),
	          _SYSTEM_STRING( "Exported" ),
	          NULL,
	          1,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "a" ),
	          _SYSTEM_STRING( "b" ),
	          _SYSTEM_STRING( "c" ),
	          NULL,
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

	result = process_status_stop(
	          process_status,
	          0,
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

	result = process_status_free(
	          &process_status,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = process_status_free(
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

	result = process_status_start(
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

	result = process_status_update(
	          NULL,
	          0,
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

	result = process_status_update_unknown_total(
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

	result = process_status_stop(
	          NULL,
	          0,
	          PROCESS_STATUS_COMPLETED,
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
	if( process_status != NULL )
	{
		process_status_free(
		 &process_status,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the process_status_initialize function with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int assorted_test_process_status_memory_failures(
     void )
{
	libcerror_error_t *error         = NULL;
	process_status_t *process_status = NULL;
	int result                       = 0;
	int test_number                  = 0;

	/* Test every malloc of process_status_initialize failing
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		assorted_test_malloc_attempts_before_fail = test_number;

		result = process_status_initialize(
		          &process_status,
		          _SYSTEM_STRING( "a" ),
		          _SYSTEM_STRING( "b" ),
		          _SYSTEM_STRING( "c" ),
		          NULL,
		          1,
		          &error );

		if( assorted_test_malloc_attempts_before_fail != -1 )
		{
			assorted_test_malloc_attempts_before_fail = -1;

			if( process_status != NULL )
			{
				process_status_free(
				 &process_status,
				 NULL );
			}
		}
		else
		{
			ASSORTED_TEST_ASSERT_IS_NULL(
			 "process_status",
			 process_status );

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
	/* Test the memset of process_status_initialize failing
	 */
	assorted_test_memset_attempts_before_fail = 0;

	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "a" ),
	          _SYSTEM_STRING( "b" ),
	          _SYSTEM_STRING( "c" ),
	          NULL,
	          1,
	          &error );

	if( assorted_test_memset_attempts_before_fail != -1 )
	{
		assorted_test_memset_attempts_before_fail = -1;

		if( process_status != NULL )
		{
			process_status_free(
			 &process_status,
			 NULL );
		}
	}
	else
	{
		ASSORTED_TEST_ASSERT_IS_NULL(
		 "process_status",
		 process_status );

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

	if( process_status != NULL )
	{
		process_status_free(
		 &process_status,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

/* Tests the process_status functions with missing date and time elements
 * Returns 1 if successful or 0 if not
 */
int assorted_test_process_status_missing_elements(
     void )
{
	libcerror_error_t *error         = NULL;
	process_status_t *process_status = NULL;
	FILE *stream                     = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	stream = file_stream_open(
	          "assorted_test_process_status_stream",
	          "w+b" );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "Export" ),
	          _SYSTEM_STRING( "exported" ),
	          _SYSTEM_STRING( "Exported" ),
	          stream,
	          1,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdatetime_elements_free(
	          &( process_status->start_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_start(
	          process_status,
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

	result = libcdatetime_elements_initialize(
	          &( process_status->start_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdatetime_elements_free(
	          &( process_status->current_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_update(
	          process_status,
	          1,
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

	result = libcdatetime_elements_initialize(
	          &( process_status->current_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdatetime_elements_free(
	          &( process_status->last_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_update(
	          process_status,
	          1,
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

	result = libcdatetime_elements_initialize(
	          &( process_status->last_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdatetime_elements_free(
	          &( process_status->current_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_update_unknown_total(
	          process_status,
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

	result = libcdatetime_elements_initialize(
	          &( process_status->current_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdatetime_elements_free(
	          &( process_status->last_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_update_unknown_total(
	          process_status,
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

	result = libcdatetime_elements_initialize(
	          &( process_status->last_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdatetime_elements_free(
	          &( process_status->last_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_stop(
	          process_status,
	          1,
	          PROCESS_STATUS_COMPLETED,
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

	result = libcdatetime_elements_initialize(
	          &( process_status->last_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdatetime_elements_free(
	          &( process_status->start_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_stop(
	          process_status,
	          1,
	          PROCESS_STATUS_COMPLETED,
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

	result = libcdatetime_elements_initialize(
	          &( process_status->start_time_elements ),
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_free(
	          &process_status,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          stream );

	stream = NULL;

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "assorted_test_process_status_stream" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( process_status != NULL )
	{
		process_status_free(
		 &process_status,
		 NULL );
	}
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	remove(
	 "assorted_test_process_status_stream" );

	return( 0 );
}

/* Tests the process_status update functions with progress beyond the total
 * Returns 1 if successful or 0 if not
 */
int assorted_test_process_status_update_progress(
     void )
{
	libcerror_error_t *error         = NULL;
	process_status_t *process_status = NULL;
	FILE *stream                     = NULL;
	int result                       = 0;

	stream = file_stream_open(
	          "assorted_test_process_status_stream",
	          "w+b" );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "Export" ),
	          _SYSTEM_STRING( "exported" ),
	          _SYSTEM_STRING( "Exported" ),
	          stream,
	          1,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* More bytes were read than the total, no time remains
	 */
	result = process_status_update(
	          process_status,
	          120,
	          100,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          "Status: at 120%." );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          "completion in 0 second(s)" );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_free(
	          &process_status,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "Export" ),
	          _SYSTEM_STRING( "exported" ),
	          _SYSTEM_STRING( "Exported" ),
	          stream,
	          1,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The input has grown more than 10 MiB since the previous total was reported
	 */
	process_status->last_bytes_total = 1;

	result = process_status_update_unknown_total(
	          process_status,
	          (size64_t) 20 * 1024 * 1024,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          "Status: exported 20 MiB" );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_free(
	          &process_status,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_initialize(
	          &process_status,
	          _SYSTEM_STRING( "Export" ),
	          _SYSTEM_STRING( "exported" ),
	          _SYSTEM_STRING( "Exported" ),
	          stream,
	          1,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* More than 30 seconds passed since the previous total was reported
	 */
	process_status->last_bytes_total = 100 * 1024 * 1024;

	result = process_status_update_unknown_total(
	          process_status,
	          2048,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = assorted_test_process_status_stream_contains(
	          stream,
	          "Status: exported 2.0 KiB" );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = process_status_free(
	          &process_status,
	          &error );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ASSORTED_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          stream );

	stream = NULL;

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "assorted_test_process_status_stream" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( process_status != NULL )
	{
		process_status_free(
		 &process_status,
		 NULL );
	}
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	remove(
	 "assorted_test_process_status_stream" );

	return( 0 );
}

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the process_status_timestamp_fprint function with malloc failing
 * Returns 1 if successful or 0 if not
 */
int assorted_test_process_status_fprint_memory_failures(
     void )
{
	FILE *stream = NULL;
	int result   = 0;

	stream = file_stream_open(
	          "assorted_test_process_status_stream",
	          "w+b" );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	assorted_test_malloc_attempts_before_fail = 0;

	process_status_timestamp_fprint(
	 stream,
	 5 );

	/* Nothing is written if the date and time elements cannot be created
	 */
	if( assorted_test_malloc_attempts_before_fail == -1 )
	{
		ASSORTED_TEST_ASSERT_EQUAL_INT(
		 "ftell",
		 (int) ftell(
		        stream ),
		 0 );
	}
	assorted_test_malloc_attempts_before_fail = -1;

	result = file_stream_close(
	          stream );

	stream = NULL;

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "assorted_test_process_status_stream" );

	return( 1 );

on_error:
	assorted_test_malloc_attempts_before_fail = -1;

	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	remove(
	 "assorted_test_process_status_stream" );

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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( ASSORTED_TEST_PROCESS_STATUS_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ )

	ASSORTED_TEST_RUN(
	 "process_status_start_update_stop",
	 assorted_test_process_status_start_update_stop );

	ASSORTED_TEST_RUN(
	 "process_status_update",
	 assorted_test_process_status_missing_elements );

	ASSORTED_TEST_RUN(
	 "process_status_update",
	 assorted_test_process_status_update_progress );

	ASSORTED_TEST_RUN(
	 "process_status_update_unknown_total",
	 assorted_test_process_status_update_unknown_total );

	ASSORTED_TEST_RUN(
	 "process_status_fprint",
	 assorted_test_process_status_fprint );

	ASSORTED_TEST_RUN(
	 "process_status_invalid_arguments",
	 assorted_test_process_status_invalid_arguments );

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	ASSORTED_TEST_RUN(
	 "process_status_memory_failures",
	 assorted_test_process_status_memory_failures );

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	ASSORTED_TEST_RUN(
	 "process_status_timestamp_fprint",
	 assorted_test_process_status_fprint_memory_failures );

#endif /* defined( HAVE_ASSORTED_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( __GNUC__ ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) */
}

