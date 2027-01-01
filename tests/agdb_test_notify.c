/*
 * Library notification functions test program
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

#include "agdb_test_libagdb.h"
#include "agdb_test_libcerror.h"
#include "agdb_test_macros.h"
#include "agdb_test_memory.h"
#include "agdb_test_unused.h"

#if defined( HAVE_AGDB_TEST_MEMORY )

static int (*agdb_test_real_fclose)(FILE *) = NULL;
int agdb_test_fclose_attempts_before_fail   = -1;

/* Custom fclose for testing error cases
 * The stream is not closed when the function fails, so that it can be closed later
 * Returns 0 if successful or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( agdb_test_real_fclose == NULL )
	{
		agdb_test_real_fclose = dlsym(
		                         RTLD_NEXT,
		                         "fclose" );

		if( agdb_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( agdb_test_fclose_attempts_before_fail == 0 )
	{
		agdb_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( agdb_test_fclose_attempts_before_fail > 0 )
	{
		agdb_test_fclose_attempts_before_fail--;
	}
	return( agdb_test_real_fclose(
	         stream ) );
}

#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */

/* Tests the libagdb_notify_set_verbose function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_notify_set_verbose(
     void )
{
	/* Test invocation of function only
	 */
	libagdb_notify_set_verbose(
	 0 );

	return( 1 );
}

/* Tests the libagdb_notify_set_stream function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_notify_set_stream(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_notify_set_stream(
	          NULL,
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
/* TODO test libcnotify_stream_set failure */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libagdb_notify_stream_open function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_notify_stream_open(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_notify_stream_open(
	          "notify_stream.log",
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
	result = libagdb_notify_stream_open(
	          NULL,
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

	/* Clean up
	 */
	result = libagdb_notify_stream_close(
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	AGDB_TEST_ASSERT_IS_NULL(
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

/* Tests the libagdb_notify_stream_close function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_notify_stream_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_notify_stream_close(
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
/* TODO test libcnotify_stream_close failure */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_AGDB_TEST_MEMORY )

/* Tests the libagdb_notify_set_stream and libagdb_notify_stream_close functions with fclose failing
 * Returns 1 if successful or 0 if not
 */
int agdb_test_notify_stream_close_with_failing_fclose(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libagdb_notify_stream_open(
	          "notify_stream.log",
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	agdb_test_fclose_attempts_before_fail = 0;

	result = libagdb_notify_stream_close(
	          &error );

	if( agdb_test_fclose_attempts_before_fail != -1 )
	{
		agdb_test_fclose_attempts_before_fail = -1;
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

		/* The stream opened by the library is closed first when another stream is set
		 */
		agdb_test_fclose_attempts_before_fail = 0;

		result = libagdb_notify_set_stream(
		          NULL,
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

		result = libagdb_notify_stream_close(
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	return( 1 );

on_error:
	agdb_test_fclose_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	libagdb_notify_stream_close(
	 NULL );

	return( 0 );
}

#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */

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
	 "libagdb_notify_set_verbose",
	 agdb_test_notify_set_verbose )

	AGDB_TEST_RUN(
	 "libagdb_notify_set_stream",
	 agdb_test_notify_set_stream )

	AGDB_TEST_RUN(
	 "libagdb_notify_stream_open",
	 agdb_test_notify_stream_open )

	AGDB_TEST_RUN(
	 "libagdb_notify_stream_close",
	 agdb_test_notify_stream_close )

#if defined( HAVE_AGDB_TEST_MEMORY )

	AGDB_TEST_RUN(
	 "libagdb_notify_stream_close with failing fclose",
	 agdb_test_notify_stream_close_with_failing_fclose )

#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

