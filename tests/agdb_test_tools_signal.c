/*
 * Tools signal functions test program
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

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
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

#include "../agdbtools/agdbtools_signal.h"

#if defined( HAVE_AGDB_TEST_MEMORY ) && !defined( WINAPI )

typedef void (*agdb_test_signal_handler_t)(int);

static agdb_test_signal_handler_t (*agdb_test_real_signal)(int, agdb_test_signal_handler_t) = NULL;
int agdb_test_signal_attempts_before_fail                                                   = -1;

/* Custom signal for testing error cases
 * Returns the previous signal handler if successful or SIG_ERR on error
 */
agdb_test_signal_handler_t signal(
                            int signal_number,
                            agdb_test_signal_handler_t signal_handler )
{
	if( agdb_test_real_signal == NULL )
	{
		agdb_test_real_signal = dlsym(
		                         RTLD_NEXT,
		                         "signal" );

		if( agdb_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( agdb_test_signal_attempts_before_fail == 0 )
	{
		agdb_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( agdb_test_signal_attempts_before_fail > 0 )
	{
		agdb_test_signal_attempts_before_fail--;
	}
	return( agdb_test_real_signal(
	         signal_number,
	         signal_handler ) );
}

#endif /* defined( HAVE_AGDB_TEST_MEMORY ) && !defined( WINAPI ) */

void agdb_test_tools_signal_handler_function(
      agdbtools_signal_t signal AGDB_TEST_ATTRIBUTE_UNUSED )
{
	AGDB_TEST_UNREFERENCED_PARAMETER( signal )
}

#if defined( WINAPI )

/* Tests the agdbtools_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_signal_handler(
     void )
{
	BOOL result = 0;

	/* Test regular cases
	 */
	result = agdbtools_signal_handler(
	          CTRL_C_EVENT );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) TRUE );

	result = agdbtools_signal_handler(
	          CTRL_LOGOFF_EVENT );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( _MSC_VER )

	/* TODO add tests for agdbtools_signal_initialize_memory_debug */

#endif /* defined( _MSC_VER ) */

#endif /* defined( WINAPI ) */

/* Tests the agdbtools_signal_attach function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_signal_attach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = agdbtools_signal_attach(
	          agdb_test_tools_signal_handler_function,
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
	result = agdbtools_signal_attach(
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

#if defined( HAVE_AGDB_TEST_MEMORY ) && !defined( WINAPI )

	/* Test agdbtools_signal_attach with signal failing
	 */
	agdb_test_signal_attempts_before_fail = 0;

	result = agdbtools_signal_attach(
	          agdb_test_tools_signal_handler_function,
	          &error );

	if( agdb_test_signal_attempts_before_fail != -1 )
	{
		agdb_test_signal_attempts_before_fail = -1;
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
#endif /* defined( HAVE_AGDB_TEST_MEMORY ) && !defined( WINAPI ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the agdbtools_signal_detach function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_signal_detach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = agdbtools_signal_detach(
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_AGDB_TEST_MEMORY ) && !defined( WINAPI )

	/* Test agdbtools_signal_detach with signal failing
	 */
	agdb_test_signal_attempts_before_fail = 0;

	result = agdbtools_signal_detach(
	          &error );

	if( agdb_test_signal_attempts_before_fail != -1 )
	{
		agdb_test_signal_attempts_before_fail = -1;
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
#endif /* defined( HAVE_AGDB_TEST_MEMORY ) && !defined( WINAPI ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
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

#if defined( WINAPI )

	AGDB_TEST_RUN(
	 "agdbtools_signal_handler",
	 agdb_test_tools_signal_handler )

#if defined( _MSC_VER )

	/* TODO add tests for agdbtools_signal_initialize_memory_debug */

#endif /* defined( _MSC_VER ) */

#endif /* defined( WINAPI ) */

	AGDB_TEST_RUN(
	 "agdbtools_signal_attach",
	 agdb_test_tools_signal_attach )

	AGDB_TEST_RUN(
	 "agdbtools_signal_detach",
	 agdb_test_tools_signal_detach )

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

