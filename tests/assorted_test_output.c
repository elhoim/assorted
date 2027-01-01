/*
 * Output functions testing program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "assorted_test_libcerror.h"
#include "assorted_test_libcnotify.h"
#include "assorted_test_macros.h"
#include "assorted_test_unused.h"

#include "../src/assorted_output.h"

/* Define to make assorted_test_output generate verbose output
#define ASSORTED_TEST_OUTPUT_VERBOSE
 */

#if defined( __GNUC__ )

/* Tests the assorted_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int assorted_test_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = assorted_output_initialize(
	          _IONBF,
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
	return( 0 );
}

/* Tests the assorted_output_initialize function with an unsupported mode
 * Returns 1 if successful or 0 if not
 */
int assorted_test_output_initialize_invalid_mode(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = assorted_output_initialize(
	          -1234,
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

/* Tests the assorted_output print functions
 * Returns 1 if successful or 0 if not
 */
int assorted_test_output_fprint(
     void )
{
	char data[ 1024 ];

	FILE *stream     = NULL;
	size_t read_size = 0;
	int result       = 0;

	stream = file_stream_open(
	          "assorted_test_output_stream",
	          "w+b" );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	/* Nothing is written without a program name or stream
	 */
	assorted_output_version_fprint(
	 stream,
	 NULL );

	assorted_output_version_fprint(
	 NULL,
	 "program" );

	assorted_output_copyright_fprint(
	 NULL );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "ftell",
	 (int) ftell( stream ),
	 0 );

	assorted_output_version_fprint(
	 stream,
	 "program" );

	assorted_output_copyright_fprint(
	 stream );

	rewind(
	 stream );

	read_size = file_stream_read(
	             stream,
	             data,
	             1023 );

	data[ read_size ] = 0;

	result = narrow_string_compare(
	          data,
	          "program " VERSION "\n\nCopyright (C) ",
	          narrow_string_length(
	           "program " VERSION "\n\nCopyright (C) " ) );

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ASSORTED_TEST_ASSERT_IS_NOT_NULL(
	 "bug report address",
	 narrow_string_search_string(
	  data,
	  "Report bugs to <" PACKAGE_BUGREPORT ">.\n",
	  read_size ) );

	result = file_stream_close(
	          stream );

	stream = NULL;

	ASSORTED_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "assorted_test_output_stream" );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	remove(
	 "assorted_test_output_stream" );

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

#if defined( HAVE_DEBUG_OUTPUT ) && defined( ASSORTED_TEST_OUTPUT_VERBOSE )
	libcnotify_verbose_set(
	 1 );
	libcnotify_stream_set(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ )

	ASSORTED_TEST_RUN(
	 "assorted_output_initialize",
	 assorted_test_output_initialize );

	ASSORTED_TEST_RUN(
	 "output_fprint",
	 assorted_test_output_fprint );

	ASSORTED_TEST_RUN(
	 "assorted_output_initialize",
	 assorted_test_output_initialize_invalid_mode );

#endif /* defined( __GNUC__ ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) */
}

