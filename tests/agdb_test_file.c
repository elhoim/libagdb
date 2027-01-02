/*
 * Library file type test program
 *
 * Copyright (C) 2014-2027, Joachim Metz <joachim.metz@gmail.com>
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "agdb_test_functions.h"
#include "agdb_test_getopt.h"
#include "agdb_test_libagdb.h"
#include "agdb_test_libbfio.h"
#include "agdb_test_libcerror.h"
#include "agdb_test_macros.h"
#include "agdb_test_memory.h"

#include "../libagdb/libagdb_file.h"

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Valid Vista LZNT1 compressed AGDB file (182 bytes, MEMO)
 */
static uint8_t agdb_test_file_compressed_vista_data[ 182 ] = {
	0x4d, 0x45, 0x4d, 0x4f, 0xa0, 0x00, 0x00, 0x00, 0xab, 0x80, 0x00, 0x0e, 0x00, 0x00, 0x00, 0xa0,
	0x00, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x00, 0x00,
	0x00, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x3a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x06, 0x00 };

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make agdb_test_file generate verbose output
#define AGDB_TEST_FILE_VERBOSE
 */

#if !defined( LIBAGDB_HAVE_BFIO )

LIBAGDB_EXTERN \
int libagdb_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBAGDB_EXTERN \
int libagdb_file_open_file_io_handle(
     libagdb_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libagdb_error_t **error );

#endif /* !defined( LIBAGDB_HAVE_BFIO ) */

/* Creates and opens a source file
 * Returns 1 if successful or -1 on error
 */
int agdb_test_file_open_source(
     libagdb_file_t **file,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "agdb_test_file_open_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libagdb_file_initialize(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize file.",
		 function );

		goto on_error;
	}
	result = libagdb_file_open_file_io_handle(
	          *file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file != NULL )
	{
		libagdb_file_free(
		 file,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source file
 * Returns 1 if successful or -1 on error
 */
int agdb_test_file_close_source(
     libagdb_file_t **file,
     libcerror_error_t **error )
{
	static char *function = "agdb_test_file_close_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( libagdb_file_close(
	     *file,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		result = -1;
	}
	if( libagdb_file_free(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libagdb_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_initialize(
     void )
{
	libagdb_file_t *file            = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_AGDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 8;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_file_initialize(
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

	file = (libagdb_file_t *) 0x12345678UL;

	result = libagdb_file_initialize(
	          &file,
	          &error );

	file = NULL;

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
		/* Test libagdb_file_initialize with malloc failing
		 */
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_file_initialize(
		          &file,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;

			if( file != NULL )
			{
				libagdb_file_free(
				 &file,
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
			 "file",
			 file );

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
		/* Test libagdb_file_initialize with memset failing
		 */
		agdb_test_memset_attempts_before_fail = test_number;

		result = libagdb_file_initialize(
		          &file,
		          &error );

		if( agdb_test_memset_attempts_before_fail != -1 )
		{
			agdb_test_memset_attempts_before_fail = -1;

			if( file != NULL )
			{
				libagdb_file_free(
				 &file,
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
			 "file",
			 file );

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
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_file_free function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_file_free(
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

/* Tests the libagdb_file_open function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libagdb_file_t *file     = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = agdb_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libagdb_file_open(
	          file,
	          narrow_source,
	          LIBAGDB_OPEN_READ,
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
	result = libagdb_file_open(
	          NULL,
	          narrow_source,
	          LIBAGDB_OPEN_READ,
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

	result = libagdb_file_open(
	          file,
	          NULL,
	          LIBAGDB_OPEN_READ,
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

	result = libagdb_file_open(
	          file,
	          narrow_source,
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

	result = libagdb_file_open(
	          file,
	          narrow_source,
	          0,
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

	/* Test open with non-existent file
	 */
	{
		libagdb_file_t *tmp_file = NULL;

		result = libagdb_file_initialize(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_open(
		          tmp_file,
		          "agdb_test_nonexistent_file.agdb",
		          LIBAGDB_OPEN_READ,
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

		result = libagdb_file_free(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	/* Test open when already opened
	 */
	result = libagdb_file_open(
	          file,
	          narrow_source,
	          LIBAGDB_OPEN_READ,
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
	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libagdb_file_open_wide function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libagdb_file_t *file     = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = agdb_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libagdb_file_open_wide(
	          file,
	          wide_source,
	          LIBAGDB_OPEN_READ,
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
	result = libagdb_file_open_wide(
	          NULL,
	          wide_source,
	          LIBAGDB_OPEN_READ,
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

	result = libagdb_file_open_wide(
	          file,
	          NULL,
	          LIBAGDB_OPEN_READ,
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

	result = libagdb_file_open_wide(
	          file,
	          wide_source,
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

	result = libagdb_file_open_wide(
	          file,
	          wide_source,
	          0,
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

	/* Test open_wide with non-existent file
	 */
	{
		libagdb_file_t *tmp_file = NULL;

		result = libagdb_file_initialize(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_open_wide(
		          tmp_file,
		          L"agdb_test_nonexistent_file.agdb",
		          LIBAGDB_OPEN_READ,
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

		result = libagdb_file_free(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	/* Test open when already opened
	 */
	result = libagdb_file_open_wide(
	          file,
	          wide_source,
	          LIBAGDB_OPEN_READ,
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
	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libagdb_file_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open_file_io_handle(
     const system_character_t *source )
{
	libagdb_file_t *file             = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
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
	result = libagdb_file_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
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

	result = libagdb_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBAGDB_OPEN_READ,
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

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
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

	/* Test additional error cases on an unopened file: file_io_handle == NULL, access_flags == 0, WRITE, open failure,
	 * and library-opened handle closed on read failure
	 */
	{
		uint8_t invalid_data[ 16 ]       = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
		libagdb_file_t *tmp_file         = NULL;
		libbfio_handle_t *bad_io_handle  = NULL;

		result = libagdb_file_initialize(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_open_file_io_handle(
		          tmp_file,
		          NULL,
		          LIBAGDB_OPEN_READ,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libagdb_file_open_file_io_handle(
		          tmp_file,
		          file_io_handle,
		          0,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libagdb_file_open_file_io_handle(
		          tmp_file,
		          file_io_handle,
		          LIBAGDB_ACCESS_FLAG_WRITE,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libbfio_file_initialize(
		          &bad_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_open_file_io_handle(
		          tmp_file,
		          bad_io_handle,
		          LIBAGDB_OPEN_READ,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libbfio_handle_free(
		          &bad_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Unopened memory range handle with invalid data: library opens it, open_read fails, on_error closes it
		 */
		result = libbfio_memory_range_initialize(
		          &bad_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_memory_range_set(
		          bad_io_handle,
		          invalid_data,
		          16,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_open_file_io_handle(
		          tmp_file,
		          bad_io_handle,
		          LIBAGDB_OPEN_READ,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libbfio_handle_free(
		          &bad_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_free(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	/* Test open when already opened
	 */
	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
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
	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_file_close function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_file_close(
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

	/* Test closing an unopened file
	 */
	{
		libagdb_file_t *tmp_file = NULL;

		result = libagdb_file_initialize(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_close(
		          tmp_file,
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

		result = libagdb_file_free(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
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

/* Tests the libagdb_file_open and libagdb_file_close functions
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open_close(
     const system_character_t *source )
{
	libagdb_file_t *file     = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libagdb_file_open_wide(
	          file,
	          source,
	          LIBAGDB_OPEN_READ,
	          &error );
#else
	result = libagdb_file_open(
	          file,
	          source,
	          LIBAGDB_OPEN_READ,
	          &error );
#endif

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_close(
	          file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libagdb_file_open_wide(
	          file,
	          source,
	          LIBAGDB_OPEN_READ,
	          &error );
#else
	result = libagdb_file_open(
	          file,
	          source,
	          LIBAGDB_OPEN_READ,
	          &error );
#endif

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_close(
	          file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_signal_abort(
     libagdb_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_file_signal_abort(
	          file,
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
	result = libagdb_file_signal_abort(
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

/* Tests the libagdb_file_get_number_of_volumes function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_get_number_of_volumes(
     libagdb_file_t *file )
{
	libcerror_error_t *error = NULL;
	int number_of_volumes    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_file_get_number_of_volumes(
	          file,
	          &number_of_volumes,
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
	result = libagdb_file_get_number_of_volumes(
	          NULL,
	          &number_of_volumes,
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

	result = libagdb_file_get_number_of_volumes(
	          file,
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

/* Tests the libagdb_file_get_volume_information function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_get_volume_information(
     libagdb_file_t *file )
{
	libagdb_volume_information_t *volume_information = 0;
	libcerror_error_t *error                         = NULL;
	int number_of_volumes                            = 0;
	int result                                       = 0;

	/* Initialize test
	 */
	result = libagdb_file_get_number_of_volumes(
	          file,
	          &number_of_volumes,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( number_of_volumes == 0 )
	{
		return( 1 );
	}
	/* Test regular cases
	 */
	result = libagdb_file_get_volume_information(
	          file,
	          0,
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "volume_information",
	 volume_information );

	/* Test error case: *volume_information != NULL
	 */
	result = libagdb_file_get_volume_information(
	          file,
	          0,
	          &volume_information,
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

	result = libagdb_volume_information_free(
	          &volume_information,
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
	result = libagdb_file_get_volume_information(
	          NULL,
	          0,
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_get_volume_information(
	          file,
	          -1,
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_get_volume_information(
	          file,
	          0,
	          NULL,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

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

/* Tests the libagdb_file_get_number_of_sources function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_get_number_of_sources(
     libagdb_file_t *file )
{
	libcerror_error_t *error = NULL;
	int number_of_sources    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_file_get_number_of_sources(
	          file,
	          &number_of_sources,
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
	result = libagdb_file_get_number_of_sources(
	          NULL,
	          &number_of_sources,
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

	result = libagdb_file_get_number_of_sources(
	          file,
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

/* Tests the libagdb_file_get_source_information function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_get_source_information(
     libagdb_file_t *file )
{
	libagdb_source_information_t *source_information = 0;
	libcerror_error_t *error                         = NULL;
	int number_of_sources                            = 0;
	int result                                       = 0;

	/* Initialize test
	 */
	result = libagdb_file_get_number_of_sources(
	          file,
	          &number_of_sources,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( number_of_sources == 0 )
	{
		return( 1 );
	}
	/* Test regular cases
	 */
	result = libagdb_file_get_source_information(
	          file,
	          0,
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "source_information",
	 source_information );

	/* Test error case: *source_information != NULL
	 */
	result = libagdb_file_get_source_information(
	          file,
	          0,
	          &source_information,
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

	result = libagdb_source_information_free(
	          &source_information,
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
	result = libagdb_file_get_source_information(
	          NULL,
	          0,
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "source_information",
	 source_information );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_get_source_information(
	          file,
	          -1,
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "source_information",
	 source_information );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_get_source_information(
	          file,
	          0,
	          NULL,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "source_information",
	 source_information );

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

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Tests the libagdb_file_open_read function and compressed file open/close
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open_read(
     void )
{
	uint8_t file_data[ 632 ];
	uint8_t bad_compressed[ 16 ] = { 'M', 'E', 'M', 'O', 0x40, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	libagdb_file_t *file                = NULL;
	libagdb_internal_file_t *internal   = NULL;
	libagdb_io_handle_t *saved_io       = NULL;
	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test compressed Vista MEMO file open_file_io_handle and close
	 */
	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          agdb_test_file_compressed_vista_data,
	          182,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_close(
	          file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases of libagdb_file_open_read and libagdb_file_signal_abort
	 */
	internal = (libagdb_internal_file_t *) file;

	result = libagdb_file_open_read(
	          NULL,
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_io            = internal->io_handle;
	internal->io_handle = NULL;

	result = libagdb_file_open_read(
	          internal,
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libagdb_file_signal_abort(
	          file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal->io_handle = saved_io;

	internal->compressed_blocks_list = (libfdata_list_t *) 0x12345678UL;

	result = libagdb_file_open_read(
	          internal,
	          file_io_handle,
	          &error );

	internal->compressed_blocks_list = NULL;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal->compressed_blocks_cache = (libfcache_cache_t *) 0x12345678UL;

	result = libagdb_file_open_read(
	          internal,
	          file_io_handle,
	          &error );

	internal->compressed_blocks_cache = NULL;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test abort flag reset and error paths:
	 * 1) truncated compressed file header (4 bytes)
	 * 2) invalid compressed blocks (Vista size 0)
	 * 3) invalid file header (uncompressed sig 0x0e with bad header_size)
	 * 4) truncated volume 0
	 * 5) truncated alignment padding before volume 1 (462 bytes)
	 * 6) truncated source 0 (550 bytes)
	 */
	agdb_test_file_build_uncompressed_data(
	 file_data );

	internal->io_handle->abort = 1;

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          4,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Invalid compressed blocks
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          bad_compressed,
	          16,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Compressed Vista file with corrupted compressed block payload (triggers compressed_blocks_cache cleanup on error)
	 */
	{
		uint8_t corrupt_vista[ 182 ];

		memory_copy(
		 corrupt_vista,
		 agdb_test_file_compressed_vista_data,
		 182 );

		corrupt_vista[ 20 ] ^= 0xff;

		result = agdb_test_open_file_io_handle(
		          &file_io_handle,
		          corrupt_vista,
		          182,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBAGDB_OPEN_READ,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = agdb_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}

	/* Invalid file header (header_size == 4)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 8 ] ),
	 4 );

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          632,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Truncated volume 0, truncated alignment padding (462), truncated source 0 (550)
	 */
	{
		size_t trunc_sizes[ 3 ] = { 100, 462, 550 };
		int idx                 = 0;

		for( idx = 0;
		     idx < 3;
		     idx++ )
		{
			agdb_test_file_build_uncompressed_data(
			 file_data );

			byte_stream_copy_from_uint32_little_endian(
			 &( file_data[ 4 ] ),
			 (uint32_t) trunc_sizes[ idx ] );

			result = agdb_test_open_file_io_handle(
			          &file_io_handle,
			          file_data,
			          trunc_sizes[ idx ],
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libagdb_file_open_file_io_handle(
			          file,
			          file_io_handle,
			          LIBAGDB_OPEN_READ,
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );

			result = agdb_test_close_file_io_handle(
			          &file_io_handle,
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
	/* Clean up
	 */
	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Builds a 3620-byte uncompressed AGDB file with 17 volumes, of which the first has 17 files, and 17 sources
 * The number of entries exceeds the number of entries initially allocated by the libcdata arrays
 */
void agdb_test_file_build_data_with_many_entries(
      uint8_t *buffer )
{
	size_t data_offset = 0;
	int entry_index    = 0;

	memory_set(
	 buffer,
	 0,
	 3620 );

	/* File header and database header
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 0x0000000eUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 4 ] ),
	 3620 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 8 ] ),
	 80 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 16 ] ),
	 56 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 20 ] ),
	 52 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 24 ] ),
	 100 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 28 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 32 ] ),
	 20 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 52 ] ),
	 17 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 64 ] ),
	 17 );

	/* Volumes: 56 bytes each, followed by the files of the first volume of 52 bytes each
	 */
	data_offset = 80;

	for( entry_index = 0;
	     entry_index < 17;
	     entry_index++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( buffer[ data_offset + 32 ] ),
		 (uint32_t) entry_index + 1 );

		if( entry_index == 0 )
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( buffer[ data_offset + 8 ] ),
			 17 );

			/* The next volume is 8 byte aligned
			 */
			data_offset += ( 17 * 52 ) + 4;
		}
		data_offset += 56;
	}
	/* Sources: 100 bytes each, with the executable filename at offset 44
	 */
	for( entry_index = 0;
	     entry_index < 17;
	     entry_index++ )
	{
		buffer[ data_offset + 44 ] = (uint8_t) ( 'A' + entry_index );

		data_offset += 100;
	}
}

/* Tests the libagdb_file_open_file_io_handle function with many entries
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open_file_io_handle_with_many_entries(
     void )
{
	uint8_t data[ 3620 ];
	uint8_t utf8_string[ 16 ];

	libagdb_file_t *file                             = NULL;
	libagdb_source_information_t *source_information = NULL;
	libagdb_volume_information_t *volume_information = NULL;
	libbfio_handle_t *file_io_handle                 = NULL;
	libcerror_error_t *error                         = NULL;
	uint32_t serial_number                           = 0;
	int number_of_files                              = 0;
	int number_of_sources                            = 0;
	int number_of_volumes                            = 0;
	int result                                       = 0;

	/* Initialize test
	 */
	agdb_test_file_build_data_with_many_entries(
	 data );

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          3620,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libagdb_file_get_number_of_volumes(
	          file,
	          &number_of_volumes,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_volumes",
	 number_of_volumes,
	 17 );

	result = libagdb_file_get_volume_information(
	          file,
	          0,
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_volume_information_get_number_of_files(
	          volume_information,
	          &number_of_files,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_files",
	 number_of_files,
	 17 );

	result = libagdb_volume_information_free(
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_get_volume_information(
	          file,
	          16,
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_volume_information_get_serial_number(
	          volume_information,
	          &serial_number,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "serial_number",
	 serial_number,
	 (uint32_t) 17 );

	result = libagdb_volume_information_free(
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_get_number_of_sources(
	          file,
	          &number_of_sources,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_sources",
	 number_of_sources,
	 17 );

	result = libagdb_file_get_source_information(
	          file,
	          16,
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_source_information_get_utf8_executable_filename(
	          source_information,
	          utf8_string,
	          16,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_string,
	          "Q",
	          2 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libagdb_source_information_free(
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The test returns early for a file without sources, hence also run it with this file
	 */
	result = agdb_test_file_get_source_information(
	          file );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases: an index that is out of bounds
	 */
	result = libagdb_file_get_source_information(
	          file,
	          17,
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	AGDB_TEST_ASSERT_IS_NULL(
	 "source_information",
	 source_information );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libagdb_file_free(
	          &file,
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
	if( source_information != NULL )
	{
		libagdb_source_information_free(
		 &source_information,
		 NULL );
	}
	if( volume_information != NULL )
	{
		libagdb_volume_information_free(
		 &volume_information,
		 NULL );
	}
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_file_open_file_io_handle function with a file IO handle that fails
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open_file_io_handle_with_failing_io(
     const uint8_t *data,
     size_t data_size )
{
	agdb_test_bfio_io_handle_t io_handle;

	libagdb_file_t *file             = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int *number_before_fail          = NULL;
	int number_of_sources            = 0;
	int number_of_volumes            = 0;
	int result                       = 0;
	int test_number                  = 0;
	int type_index                   = 0;

	/* Initialize test
	 */
	result = agdb_test_bfio_io_handle_initialize(
	          &file_io_handle,
	          &io_handle,
	          data,
	          data_size,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test determining if the file IO handle is open and opening it failing
	 */
	for( type_index = 0;
	     type_index < 2;
	     type_index++ )
	{
		io_handle.is_open_fails = (int) ( type_index == 0 );
		io_handle.open_fails    = (int) ( type_index == 1 );

		result = libagdb_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBAGDB_OPEN_READ,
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
	io_handle.is_open_fails = 0;
	io_handle.open_fails    = 0;

	/* Test every read and every seek failing
	 */
	for( type_index = 0;
	     type_index < 2;
	     type_index++ )
	{
		if( type_index == 0 )
		{
			number_before_fail = &( io_handle.number_of_reads_before_fail );
		}
		else
		{
			number_before_fail = &( io_handle.number_of_seeks_before_fail );
		}
		for( test_number = 0;
		     test_number < 256;
		     test_number++ )
		{
			*number_before_fail = test_number;

			result = libagdb_file_open_file_io_handle(
			          file,
			          file_io_handle,
			          LIBAGDB_OPEN_READ,
			          &error );

			if( *number_before_fail != -1 )
			{
				*number_before_fail = -1;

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

			/* The file IO handle opened by the library must be closed again
			 */
			AGDB_TEST_ASSERT_EQUAL_INT(
			 "io_handle.is_open",
			 io_handle.is_open,
			 0 );
		}
		AGDB_TEST_ASSERT_GREATER_THAN_INT(
		 "test_number",
		 test_number,
		 1 );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_close(
		          file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	/* Test libagdb_file_close with the close of the file IO handle failing
	 */
	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle.close_fails = 1;

	result = libagdb_file_close(
	          file,
	          &error );

	io_handle.close_fails = 0;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The values read from the file must be freed nevertheless
	 */
	result = libagdb_file_get_number_of_volumes(
	          file,
	          &number_of_volumes,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_volumes",
	 number_of_volumes,
	 0 );

	result = libagdb_file_get_number_of_sources(
	          file,
	          &number_of_sources,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_sources",
	 number_of_sources,
	 0 );

	/* Test libagdb_file_free with the close of the file IO handle failing
	 */
	io_handle.is_open = 0;

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle.close_fails = 1;

	result = libagdb_file_free(
	          &file,
	          &error );

	io_handle.close_fails = 0;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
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
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_file_close function with values that cannot be freed or resized
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_close_with_invalid_values(
     void )
{
	uint8_t data[ 632 ];

	agdb_test_bfio_io_handle_t io_handle;

	libagdb_file_t *file                   = NULL;
	libagdb_internal_file_t *internal_file = NULL;
	libbfio_handle_t *file_io_handle       = NULL;
	libcdata_array_t *saved_array          = NULL;
	libcdata_array_t **array               = NULL;
	libcerror_error_t *error               = NULL;
	int array_index                        = 0;
	int result                             = 0;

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

	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file = (libagdb_internal_file_t *) file;

	/* Test error cases: the volumes array and the sources array cannot be resized
	 */
	for( array_index = 0;
	     array_index < 2;
	     array_index++ )
	{
		result = libagdb_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBAGDB_OPEN_READ,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( array_index == 0 )
		{
			array = &( internal_file->volumes_array );
		}
		else
		{
			array = &( internal_file->sources_array );
		}
		saved_array = *array;
		*array      = NULL;

		result = libagdb_file_close(
		          file,
		          &error );

		*array = saved_array;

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
	/* Test error cases: freeing the file IO handle fails since it cannot be closed
	 */
	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Make the library own the file IO handle, as if it was opened by filename
	 */
	internal_file->file_io_handle_created_in_library = 1;
	io_handle.close_fails                            = 1;

	result = libagdb_file_close(
	          file,
	          &error );

	/* The file IO handle is freed by the library
	 */
	file_io_handle = NULL;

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
	result = libagdb_file_free(
	          &file,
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
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_AGDB_TEST_MEMORY )

/* Tests the libagdb_file_open_file_io_handle function with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open_file_io_handle_with_failing_memory(
     const uint8_t *data,
     size_t data_size )
{
	agdb_test_bfio_io_handle_t io_handle;

	/* With optimization the compiler can remove the check of the memset and memcpy return values
	 */
	int *attempts_before_fail[ ]     = {
		&agdb_test_malloc_attempts_before_fail,
#if defined( OPTIMIZATION_DISABLED )
		&agdb_test_memset_attempts_before_fail,
		&agdb_test_memcpy_attempts_before_fail,
#endif
		&agdb_test_realloc_attempts_before_fail };

	libagdb_file_t *file             = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int function_index               = 0;
	int result                       = 0;
	int test_number                  = 0;

	/* Initialize test
	 */
	result = agdb_test_bfio_io_handle_initialize(
	          &file_io_handle,
	          &io_handle,
	          data,
	          data_size,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( function_index = 0;
	     function_index < (int) ( sizeof( attempts_before_fail ) / sizeof( int * ) );
	     function_index++ )
	{
		/* A new file is used since its arrays keep their allocated size after close
		 */
		result = libagdb_file_initialize(
		          &file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		for( test_number = 0;
		     test_number < 1024;
		     test_number++ )
		{
			*( attempts_before_fail[ function_index ] ) = test_number;

			result = libagdb_file_open_file_io_handle(
			          file,
			          file_io_handle,
			          LIBAGDB_OPEN_READ,
			          &error );

			if( *( attempts_before_fail[ function_index ] ) != -1 )
			{
				*( attempts_before_fail[ function_index ] ) = -1;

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
		 1024 );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_free(
		          &file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#if defined( OPTIMIZATION_DISABLED )

	/* Test libagdb_file_close with memset failing while clearing the IO handle
	 */
	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	agdb_test_memset_attempts_before_fail = 0;

	result = libagdb_file_close(
	          file,
	          &error );

	if( agdb_test_memset_attempts_before_fail != -1 )
	{
		agdb_test_memset_attempts_before_fail = -1;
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
	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( OPTIMIZATION_DISABLED ) */

	/* Clean up
	 */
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
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_file_open and libagdb_file_open_wide functions with failing malloc
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open_with_failing_memory(
     void )
{
	uint8_t data[ 632 ];

	libagdb_file_t *file     = NULL;
	libcerror_error_t *error = NULL;
	FILE *temp_file          = NULL;
	size_t write_count       = 0;
	int result               = 0;
	int test_number          = 0;

	/* Initialize test
	 * A small file is used, since the open is repeated for every allocation
	 */
	agdb_test_file_build_uncompressed_data(
	 data );

	temp_file = fopen(
	             "agdb_test_file_memory_temp.agdb",
	             "wb" );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "temp_file",
	 temp_file );

	write_count = fwrite(
	               data,
	               1,
	               632,
	               temp_file );

	fclose(
	 temp_file );

	AGDB_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) 632 );

	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test every allocation failing until the open succeeds
	 */
	for( test_number = 0;
	     test_number < 1024;
	     test_number++ )
	{
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_file_open(
		          file,
		          "agdb_test_file_memory_temp.agdb",
		          LIBAGDB_OPEN_READ,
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
	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_close(
	          file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	for( test_number = 0;
	     test_number < 1024;
	     test_number++ )
	{
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_file_open_wide(
		          file,
		          L"agdb_test_file_memory_temp.agdb",
		          LIBAGDB_OPEN_READ,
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
	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_close(
	          file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Clean up
	 */
	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "agdb_test_file_memory_temp.agdb" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	remove(
	 "agdb_test_file_memory_temp.agdb" );

	return( 0 );
}

#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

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
#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )
	uint8_t data_with_many_entries[ 3620 ];
	uint8_t uncompressed_data[ 632 ];
#endif

	libagdb_file_t *file             = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
	int created_temp_file            = 0;
	int result                       = 0;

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
		             "agdb_test_file_temp.agdb",
		             "wb" );

		if( temp_file != NULL )
		{
			if( fwrite(
			     temp_data,
			     1,
			     632,
			     temp_file ) == 632 )
			{
				source            = _SYSTEM_STRING( "agdb_test_file_temp.agdb" );
				created_temp_file = 1;
			}
			fclose(
			 temp_file );
		}
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( AGDB_TEST_FILE_VERBOSE )
	libagdb_notify_set_verbose(
	 1 );
	libagdb_notify_set_stream(
	 stderr,
	 NULL );
#endif

	AGDB_TEST_RUN(
	 "libagdb_file_initialize",
	 agdb_test_file_initialize );

	AGDB_TEST_RUN(
	 "libagdb_file_free",
	 agdb_test_file_free );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libagdb_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open",
		 agdb_test_file_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open_wide",
		 agdb_test_file_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open_file_io_handle",
		 agdb_test_file_open_file_io_handle,
		 source );

		AGDB_TEST_RUN(
		 "libagdb_file_close",
		 agdb_test_file_close );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open_close",
		 agdb_test_file_open_close,
		 source );

		/* Initialize file for tests
		 */
		result = agdb_test_file_open_source(
		          &file,
		          file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NOT_NULL(
		 "file",
		 file );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_signal_abort",
		 agdb_test_file_signal_abort,
		 file );

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

		AGDB_TEST_RUN(
		 "libagdb_file_open_read",
		 agdb_test_file_open_read );

		agdb_test_file_build_uncompressed_data(
		 uncompressed_data );

		agdb_test_file_build_data_with_many_entries(
		 data_with_many_entries );

		AGDB_TEST_RUN(
		 "libagdb_file_open_file_io_handle with many entries",
		 agdb_test_file_open_file_io_handle_with_many_entries );

		AGDB_TEST_RUN(
		 "libagdb_file_close with invalid values",
		 agdb_test_file_close_with_invalid_values );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open_file_io_handle with failing IO of uncompressed data",
		 agdb_test_file_open_file_io_handle_with_failing_io,
		 uncompressed_data,
		 632 );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open_file_io_handle with failing IO of compressed data",
		 agdb_test_file_open_file_io_handle_with_failing_io,
		 agdb_test_file_compressed_vista_data,
		 182 );

#if defined( HAVE_AGDB_TEST_MEMORY )

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open_file_io_handle with failing memory of uncompressed data",
		 agdb_test_file_open_file_io_handle_with_failing_memory,
		 uncompressed_data,
		 632 );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open_file_io_handle with failing memory of compressed data",
		 agdb_test_file_open_file_io_handle_with_failing_memory,
		 agdb_test_file_compressed_vista_data,
		 182 );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open_file_io_handle with failing memory of many entries",
		 agdb_test_file_open_file_io_handle_with_failing_memory,
		 data_with_many_entries,
		 3620 );

		AGDB_TEST_RUN(
		 "libagdb_file_open with failing memory",
		 agdb_test_file_open_with_failing_memory );

#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */
#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_get_number_of_volumes",
		 agdb_test_file_get_number_of_volumes,
		 file );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_get_volume_information",
		 agdb_test_file_get_volume_information,
		 file );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_get_number_of_sources",
		 agdb_test_file_get_number_of_sources,
		 file );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_get_source_information",
		 agdb_test_file_get_source_information,
		 file );

		/* Clean up
		 */
		result = agdb_test_file_close_source(
		          &file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	if( created_temp_file != 0 )
	{
		remove(
		 "agdb_test_file_temp.agdb" );
	}
	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( created_temp_file != 0 )
	{
		remove(
		 "agdb_test_file_temp.agdb" );
	}
	return( EXIT_FAILURE );
}

