/*
 * Tools info_handle type test program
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
#include <memory.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_STRING_H ) || defined( WINAPI )
#include <string.h>
#endif

#include "agdb_test_functions.h"
#include "agdb_test_getopt.h"
#include "agdb_test_libagdb.h"
#include "agdb_test_libbfio.h"
#include "agdb_test_libcerror.h"
#include "agdb_test_macros.h"
#include "agdb_test_memory.h"
#include "agdb_test_unused.h"

#include "../agdbtools/agdbinput.h"
#include "../agdbtools/info_handle.h"

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )
#include "../libagdb/libagdb_file.h"
#include "../libagdb/libagdb_libcdata.h"
#endif

#if !defined( LIBAGDB_HAVE_BFIO )

LIBAGDB_EXTERN \
int libagdb_file_open_file_io_handle(
     libagdb_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libagdb_error_t **error );

#endif /* !defined( LIBAGDB_HAVE_BFIO ) */

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_AGDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 8;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with malloc failing
		 */
		agdb_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			AGDB_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			AGDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with memset failing
		 */
		agdb_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( agdb_test_memset_attempts_before_fail != -1 )
		{
			agdb_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			AGDB_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the agdbinput_determine_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_agdbinput_determine_ascii_codepage(
     void )
{
	int ascii_codepage         = 0;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = agdbinput_determine_ascii_codepage(
	          NULL,
	          &ascii_codepage,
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

	result = agdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "ascii" ),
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

	/* Test regular cases
	 */
	result = agdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "ascii" ),
	          &ascii_codepage,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBAGDB_CODEPAGE_ASCII );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = agdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1252" ),
	          &ascii_codepage,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBAGDB_CODEPAGE_WINDOWS_1252 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = agdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows_1252" ),
	          &ascii_codepage,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBAGDB_CODEPAGE_WINDOWS_1252 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_ISO_CODEPAGES )

	result = agdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "iso-8859-1" ),
	          &ascii_codepage,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBAGDB_CODEPAGE_ISO_8859_1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_ISO_CODEPAGES ) */

	/* Test unsupported value
	 */
	result = agdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "unsupported" ),
	          &ascii_codepage,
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

/* Tests the agdbinput_determine_ascii_codepage function with every Windows codepage
 * Returns 1 if successful or 0 if not
 */
int agdb_test_agdbinput_determine_windows_ascii_codepage(
     void )
{
	const system_character_t *strings[ 12 ] = {
		_SYSTEM_STRING( "windows-874" ),
		_SYSTEM_STRING( "windows-932" ),
		_SYSTEM_STRING( "windows_936" ),
		_SYSTEM_STRING( "windows-1250" ),
		_SYSTEM_STRING( "windows-1251" ),
		_SYSTEM_STRING( "windows-1252" ),
		_SYSTEM_STRING( "windows-1253" ),
		_SYSTEM_STRING( "windows-1254" ),
		_SYSTEM_STRING( "windows-1255" ),
		_SYSTEM_STRING( "windows-1256" ),
		_SYSTEM_STRING( "windows-1257" ),
		_SYSTEM_STRING( "windows_1258" ) };

	int expected_codepages[ 12 ] = {
		LIBAGDB_CODEPAGE_WINDOWS_874,
		LIBAGDB_CODEPAGE_WINDOWS_932,
		LIBAGDB_CODEPAGE_WINDOWS_936,
		LIBAGDB_CODEPAGE_WINDOWS_1250,
		LIBAGDB_CODEPAGE_WINDOWS_1251,
		LIBAGDB_CODEPAGE_WINDOWS_1252,
		LIBAGDB_CODEPAGE_WINDOWS_1253,
		LIBAGDB_CODEPAGE_WINDOWS_1254,
		LIBAGDB_CODEPAGE_WINDOWS_1255,
		LIBAGDB_CODEPAGE_WINDOWS_1256,
		LIBAGDB_CODEPAGE_WINDOWS_1257,
		LIBAGDB_CODEPAGE_WINDOWS_1258 };

	const system_character_t *unsupported_strings[ 5 ] = {
		_SYSTEM_STRING( "utf-8" ),
		_SYSTEM_STRING( "windows+874" ),
		_SYSTEM_STRING( "windows-999" ),
		_SYSTEM_STRING( "windows+1252" ),
		_SYSTEM_STRING( "windows-9999" ) };

	libcerror_error_t *error = NULL;
	int ascii_codepage       = 0;
	int result               = 0;
	int string_index         = 0;

	/* Test regular cases
	 */
	for( string_index = 0;
	     string_index < 12;
	     string_index++ )
	{
		ascii_codepage = 0;

		result = agdbinput_determine_ascii_codepage(
		          strings[ string_index ],
		          &ascii_codepage,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "ascii_codepage",
		 ascii_codepage,
		 expected_codepages[ string_index ] );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test unsupported values
	 */
	for( string_index = 0;
	     string_index < 5;
	     string_index++ )
	{
		ascii_codepage = -1;

		result = agdbinput_determine_ascii_codepage(
		          unsupported_strings[ string_index ],
		          &ascii_codepage,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "ascii_codepage",
		 ascii_codepage,
		 -1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the info_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_info_handle_set_ascii_codepage(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "ascii" ),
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

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "ascii" ),
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported value
	 */
	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases with an invalid string
	 */
	result = info_handle_set_ascii_codepage(
	          info_handle,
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_info_handle_signal_abort(
      const system_character_t *source )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_signal_abort(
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

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test signal abort with an input file that is not open
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_signal_abort(
		          info_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close_input(
		          info_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = info_handle_free(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open_input function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_info_handle_open_input(
      const system_character_t *source )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "agdb_test_tools_info_handle_nonexistent.agdb" ),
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

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening a file that does not exist
	 */
	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "agdb_test_tools_info_handle_nonexistent.agdb" ),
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

	/* Test regular cases
	 */
	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close_input(
		          info_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = info_handle_free(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_close_input function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_info_handle_close_input(
      const system_character_t *source )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_close_input(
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

	/* Test closing an input file that is not open
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_close_input(
	          info_handle,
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

	/* Test regular cases
	 */
	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close_input(
		          info_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = info_handle_free(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_file_fprint function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_info_handle_file_fprint(
      const system_character_t *source )
{
	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_file_fprint(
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

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Redirect the notification stream to prevent output to stdout
	 */
	notify_stream = file_stream_open(
	                 "agdb_test_tools_info_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	if( notify_stream == NULL )
	{
		return( 0 );
	}
	info_handle->notify_stream = notify_stream;

	/* Test print with an input file that is not open
	 */
	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_file_fprint(
		          info_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close_input(
		          info_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_stream_close(
	     notify_stream ) != 0 )
	{
		return( 0 );
	}
	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

#if !defined( LIBAGDB_DLL_IMPORT )

/* Prints the information of a file read from test data into a log file
 * Returns the result of info_handle_file_fprint or -2 if the file could not be prepared
 */
int agdb_test_tools_info_handle_file_fprint_data(
     uint8_t *data,
     size_t data_size,
     int number_of_malloc_attempts_before_fail AGDB_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	info_handle_t *info_handle       = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	FILE *notify_stream              = NULL;
	int result                       = -2;

	notify_stream = file_stream_open(
	                 "agdb_test_tools_info_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	if( ( notify_stream != NULL )
	 && ( agdb_test_open_file_io_handle(
	       &file_io_handle,
	       data,
	       data_size,
	       error ) == 1 )
	 && ( info_handle_initialize(
	       &info_handle,
	       error ) == 1 )
	 && ( libagdb_file_open_file_io_handle(
	       info_handle->input_file,
	       file_io_handle,
	       LIBAGDB_OPEN_READ,
	       error ) == 1 ) )
	{
		info_handle->notify_stream = notify_stream;

		/* Prevent the C library from allocating a stream buffer while printing
		 */
		setvbuf(
		 notify_stream,
		 NULL,
		 _IONBF,
		 0 );

#if defined( HAVE_AGDB_TEST_MEMORY )
		agdb_test_malloc_attempts_before_fail = number_of_malloc_attempts_before_fail;
#else
		AGDB_TEST_UNREFERENCED_PARAMETER( number_of_malloc_attempts_before_fail )
#endif
		result = info_handle_file_fprint(
		          info_handle,
		          error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	return( result );
}

/* Reads the log file as a string
 * The log file is read in text mode so that end of line characters are the same on all platforms
 * Returns 1 if successful or -1 on error
 */
int agdb_test_tools_info_handle_read_log(
     char *string,
     size_t string_size )
{
	FILE *stream      = NULL;
	size_t read_count = 0;

	stream = file_stream_open(
	          "agdb_test_tools_info_handle.log",
	          FILE_STREAM_OPEN_READ );

	if( stream == NULL )
	{
		return( -1 );
	}
	read_count = file_stream_read(
	              stream,
	              string,
	              string_size - 1 );

	string[ read_count ] = 0;

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the output and error cases of the info_handle_file_fprint function with test data
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_info_handle_file_fprint_with_data(
     void )
{
	uint8_t data[ 632 ];
	char output[ 2048 ];

	const char *expected_strings[ 4 ] = {
		"Volumes:\n"
		"\tNumber of volumes\t\t: 2\n"
		"\n"
		"Volume: 1 information:\n"
		"\tDevice path\t\t\t: \\DEVICE\\HARDDISKVOLUME2\n",

		"Files:\n"
		"\tNumber of files\t\t\t: 1\n"
		"\n"
		"File: 1 information:\n"
		"\tPath\t\t\t\t: \\WINDOWS\\WINSXS\\FILEMAPS\\",

		"Volume: 2 information:\n"
		"\tDevice path\t\t\t: TEST\n"
		"\tCreation time\t\t\t: Jan 01, 1601 00:00:00.000000000 UTC\n"
		"\tSerial number\t\t\t: 0x00000000\n",

		"Sources:\n"
		"\tNumber of sources\t\t: 1\n"
		"\n"
		"Source: 1 information:\n"
		"\tExecutable filename\t\t: TEST.EXE\n" };

	/* The offsets of a UTF-16 character in the device path of volume 1, in the path of file 1
	 * and in the device path of volume 2
	 */
	size_t surrogate_offsets[ 3 ] = { 138, 238, 522 };

	libcerror_error_t *error = NULL;
	int result               = 0;
	int test_number          = 0;

	/* Test regular cases
	 */
	agdb_test_file_build_uncompressed_data(
	 data );

	result = agdb_test_tools_info_handle_file_fprint_data(
	          data,
	          632,
	          -1,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = agdb_test_tools_info_handle_read_log(
	          output,
	          2048 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		AGDB_TEST_ASSERT_IS_NOT_NULL(
		 "output",
		 strstr(
		  output,
		  expected_strings[ test_number ] ) );
	}
	/* Test error cases: strings that contain an unpaired UTF-16 low surrogate
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		agdb_test_file_build_uncompressed_data(
		 data );

		data[ surrogate_offsets[ test_number ] ]     = 0x00;
		data[ surrogate_offsets[ test_number ] + 1 ] = 0xdc;

		result = agdb_test_tools_info_handle_file_fprint_data(
		          data,
		          632,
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
	}
	/* Test a volume creation time that is after the year 9999, which is printed in hexadecimal
	 */
	agdb_test_file_build_uncompressed_data(
	 data );

	memory_set(
	 &( data[ 104 ] ),
	 0xff,
	 8 );

	result = agdb_test_tools_info_handle_file_fprint_data(
	          data,
	          632,
	          -1,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = agdb_test_tools_info_handle_read_log(
	          output,
	          2048 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "\tCreation time\t\t\t: (0xffffffff 0xffffffff) UTC\n" ) );

#if defined( HAVE_AGDB_TEST_MEMORY )

	/* Test error cases: every allocation failing
	 */
	agdb_test_file_build_uncompressed_data(
	 data );

	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		result = agdb_test_tools_info_handle_file_fprint_data(
		          data,
		          632,
		          test_number,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;

			break;
		}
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
	AGDB_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 64 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

/* Tests the info_handle functions with an input file that fails
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_info_handle_with_failing_input(
     void )
{
	uint8_t data[ 632 ];

	agdb_test_bfio_io_handle_t io_handle;

	info_handle_t *info_handle       = NULL;
	libagdb_file_t *input_file       = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	FILE *notify_stream              = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	agdb_test_file_build_uncompressed_data(
	 data );

	result = agdb_test_bfio_io_handle_initialize(
	          &file_io_handle,
	          &io_handle,
	          data,
	          632,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 "agdb_test_tools_info_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	/* Test info_handle_file_fprint without an input file
	 */
	input_file              = info_handle->input_file;
	info_handle->input_file = NULL;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	info_handle->input_file = input_file;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test info_handle_free with the close of the input file failing
	 */
	result = libagdb_file_open_file_io_handle(
	          info_handle->input_file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle.close_fails = 1;

	result = info_handle_free(
	          &info_handle,
	          &error );

	io_handle.close_fails = 0;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	file_stream_close(
	 notify_stream );

	notify_stream = NULL;

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ )

/* Tests the info_handle functions with an input file that has invalid internal values
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_info_handle_with_invalid_input_file(
     void )
{
	uint8_t data[ 632 ];

	info_handle_t *info_handle             = NULL;
	libagdb_internal_file_t *internal_file = NULL;
	libagdb_io_handle_t *saved_io_handle   = NULL;
	libbfio_handle_t *file_io_handle       = NULL;
	libcdata_array_t *saved_sources_array  = NULL;
	libcerror_error_t *error               = NULL;
	FILE *notify_stream                    = NULL;
	int result                             = 0;

	/* Initialize test
	 */
	agdb_test_file_build_uncompressed_data(
	 data );

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          632,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_open_file_io_handle(
	          info_handle->input_file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 "agdb_test_tools_info_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;
	internal_file              = (libagdb_internal_file_t *) info_handle->input_file;

	/* Test info_handle_signal_abort with an input file that cannot be signalled
	 */
	saved_io_handle          = internal_file->io_handle;
	internal_file->io_handle = NULL;

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	internal_file->io_handle = saved_io_handle;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test info_handle_file_fprint without a sources array
	 */
	saved_sources_array          = internal_file->sources_array;
	internal_file->sources_array = NULL;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	internal_file->sources_array = saved_sources_array;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test info_handle_file_fprint with a source that is missing
	 */
	result = libcdata_array_resize(
	          internal_file->sources_array,
	          2,
	          NULL,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_fprint(
	          info_handle,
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
	file_stream_close(
	 notify_stream );

	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) */

#endif /* !defined( LIBAGDB_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	system_character_t *source = NULL;
	system_integer_t option    = 0;
	int created_temp_file      = 0;

	while( ( option = agdb_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	else
	{
		uint8_t temp_data[ 632 ];
		FILE *temp_file = NULL;

		agdb_test_file_build_uncompressed_data(
		 temp_data );

		temp_file = fopen(
		             "agdb_test_tools_info_handle_temp.agdb",
		             "wb" );

		if( temp_file != NULL )
		{
			if( fwrite(
			     temp_data,
			     1,
			     632,
			     temp_file ) == 632 )
			{
				source            = _SYSTEM_STRING( "agdb_test_tools_info_handle_temp.agdb" );
				created_temp_file = 1;
			}
			fclose(
			 temp_file );
		}
	}
	AGDB_TEST_RUN(
	 "info_handle_initialize",
	 agdb_test_tools_info_handle_initialize );

	AGDB_TEST_RUN(
	 "info_handle_free",
	 agdb_test_tools_info_handle_free );

	AGDB_TEST_RUN(
	 "agdbinput_determine_ascii_codepage",
	 agdb_test_agdbinput_determine_ascii_codepage );

	AGDB_TEST_RUN(
	 "agdbinput_determine_ascii_codepage with Windows codepages",
	 agdb_test_agdbinput_determine_windows_ascii_codepage );

	AGDB_TEST_RUN(
	 "info_handle_set_ascii_codepage",
	 agdb_test_tools_info_handle_set_ascii_codepage );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	AGDB_TEST_RUN_WITH_ARGS(
	 "info_handle_signal_abort",
	 agdb_test_tools_info_handle_signal_abort,
	 source );

	AGDB_TEST_RUN_WITH_ARGS(
	 "info_handle_open_input",
	 agdb_test_tools_info_handle_open_input,
	 source );

	AGDB_TEST_RUN_WITH_ARGS(
	 "info_handle_close_input",
	 agdb_test_tools_info_handle_close_input,
	 source );

	AGDB_TEST_RUN_WITH_ARGS(
	 "info_handle_file_fprint",
	 agdb_test_tools_info_handle_file_fprint,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

#if !defined( LIBAGDB_DLL_IMPORT )

	AGDB_TEST_RUN(
	 "info_handle_file_fprint with test data",
	 agdb_test_tools_info_handle_file_fprint_with_data );

	AGDB_TEST_RUN(
	 "info_handle with failing input",
	 agdb_test_tools_info_handle_with_failing_input );

#if defined( __GNUC__ )

	AGDB_TEST_RUN(
	 "info_handle with invalid input file",
	 agdb_test_tools_info_handle_with_invalid_input_file );

#endif /* defined( __GNUC__ ) */

#endif /* !defined( LIBAGDB_DLL_IMPORT ) */

	if( created_temp_file != 0 )
	{
		remove(
		 "agdb_test_tools_info_handle_temp.agdb" );
	}
	return( EXIT_SUCCESS );

on_error:
	if( created_temp_file != 0 )
	{
		remove(
		 "agdb_test_tools_info_handle_temp.agdb" );
	}
	return( EXIT_FAILURE );
}

