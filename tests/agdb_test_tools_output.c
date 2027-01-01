/*
 * Tools output functions test program
 *
 * Copyright (C) 2014-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <file_stream.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define AGDB_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( AGDB_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef AGDB_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "agdb_test_libcerror.h"
#include "agdb_test_macros.h"
#include "agdb_test_memory.h"
#include "agdb_test_unused.h"

#include "../agdbtools/agdbtools_output.h"

#if defined( HAVE_AGDB_TEST_MEMORY )

static int (*agdb_test_real_setvbuf)(FILE *, char *, int, size_t) = NULL;
int agdb_test_setvbuf_attempts_before_fail                        = -1;

/* Custom setvbuf for testing error cases
 * Returns 0 if successful or non-zero on error
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	if( agdb_test_real_setvbuf == NULL )
	{
		agdb_test_real_setvbuf = dlsym(
		                          RTLD_NEXT,
		                          "setvbuf" );

		if( agdb_test_real_setvbuf == NULL )
		{
			return( -1 );
		}
	}
	if( agdb_test_setvbuf_attempts_before_fail == 0 )
	{
		agdb_test_setvbuf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( agdb_test_setvbuf_attempts_before_fail > 0 )
	{
		agdb_test_setvbuf_attempts_before_fail--;
	}
	return( agdb_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */

/* Tests the agdbtools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

#if defined( HAVE_AGDB_TEST_MEMORY )
	int test_number          = 0;
#endif

	result = agdbtools_output_initialize(
	          _IONBF,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = agdbtools_output_initialize(
	          -1,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_AGDB_TEST_MEMORY )

	/* Test agdbtools_output_initialize with setvbuf failing for stdout and for stderr
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		agdb_test_setvbuf_attempts_before_fail = test_number;

		result = agdbtools_output_initialize(
		          _IONBF,
		          &error );

		if( agdb_test_setvbuf_attempts_before_fail != -1 )
		{
			agdb_test_setvbuf_attempts_before_fail = -1;
		}
		else
		{
			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			AGDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the agdbtools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_output_copyright_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = file_stream_open(
	          "agdb_test_tools_output.log",
	          FILE_STREAM_OPEN_WRITE );

	if( stream == NULL )
	{
		return( 0 );
	}
	agdbtools_output_copyright_fprint(
	 stream );

	/* Test invocation with a NULL stream
	 */
	agdbtools_output_copyright_fprint(
	 NULL );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Tests the agdbtools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_output_version_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = file_stream_open(
	          "agdb_test_tools_output.log",
	          FILE_STREAM_OPEN_WRITE );

	if( stream == NULL )
	{
		return( 0 );
	}
	agdbtools_output_version_fprint(
	 stream,
	 "agdbinfo" );

	/* Test invocation with NULL arguments
	 */
	agdbtools_output_version_fprint(
	 NULL,
	 "agdbinfo" );

	agdbtools_output_version_fprint(
	 stream,
	 NULL );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Tests the agdbtools_output_version_detailed_fprint function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_output_version_detailed_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = file_stream_open(
	          "agdb_test_tools_output.log",
	          FILE_STREAM_OPEN_WRITE );

	if( stream == NULL )
	{
		return( 0 );
	}
	agdbtools_output_version_detailed_fprint(
	 stream,
	 "agdbinfo" );

	/* Test invocation with NULL arguments
	 */
	agdbtools_output_version_detailed_fprint(
	 NULL,
	 "agdbinfo" );

	agdbtools_output_version_detailed_fprint(
	 stream,
	 NULL );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc AGDB_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] AGDB_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc AGDB_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] AGDB_TEST_ATTRIBUTE_UNUSED )
#endif
{
	AGDB_TEST_UNREFERENCED_PARAMETER( argc )
	AGDB_TEST_UNREFERENCED_PARAMETER( argv )

	AGDB_TEST_RUN(
	 "agdbtools_output_initialize",
	 agdb_test_tools_output_initialize )

	AGDB_TEST_RUN(
	 "agdbtools_output_copyright_fprint",
	 agdb_test_tools_output_copyright_fprint )

	AGDB_TEST_RUN(
	 "agdbtools_output_version_fprint",
	 agdb_test_tools_output_version_fprint )

	AGDB_TEST_RUN(
	 "agdbtools_output_version_detailed_fprint",
	 agdb_test_tools_output_version_detailed_fprint )

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

