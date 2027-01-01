/*
 * Library support functions test program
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
#include "agdb_test_unused.h"

#if !defined( LIBAGDB_HAVE_BFIO )

LIBAGDB_EXTERN \
int libagdb_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

#endif /* !defined( LIBAGDB_HAVE_BFIO ) */

/* Tests the libagdb_get_version function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_get_version(
     void )
{
	const char *version_string = NULL;
	int result                 = 0;

	version_string = libagdb_get_version();

	result = narrow_string_compare(
	          version_string,
	          LIBAGDB_VERSION_STRING,
	          9 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libagdb_get_access_flags_read function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_get_access_flags_read(
     void )
{
	int access_flags = 0;

	access_flags = libagdb_get_access_flags_read();

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBAGDB_ACCESS_FLAG_READ );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libagdb_get_codepage function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_get_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int result               = 0;

	result = libagdb_get_codepage(
	          &codepage,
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
	result = libagdb_get_codepage(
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

/* Tests the libagdb_set_codepage function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_set_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libagdb_set_codepage(
	          0,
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
	result = libagdb_set_codepage(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libagdb_check_file_signature function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_check_file_signature(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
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

		/* Test check file signature
		 */
		result = libagdb_check_file_signature(
		          narrow_source,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libagdb_check_file_signature(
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

	result = libagdb_check_file_signature(
	          "",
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

	result = libagdb_check_file_signature(
	          "agdb_test_nonexistent_file.agdb",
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

	if( source != NULL )
	{
#if defined( HAVE_AGDB_TEST_MEMORY )

		/* Test libagdb_check_file_signature with malloc failing in libbfio_file_initialize
		 */
		agdb_test_malloc_attempts_before_fail = 0;

		result = libagdb_check_file_signature(
		          narrow_source,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;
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
#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libagdb_check_file_signature_wide function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_check_file_signature_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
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

		/* Test check file signature
		 */
		result = libagdb_check_file_signature_wide(
		          wide_source,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libagdb_check_file_signature_wide(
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

	result = libagdb_check_file_signature_wide(
	          L"",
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

	result = libagdb_check_file_signature_wide(
	          L"agdb_test_nonexistent_file.agdb",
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

	if( source != NULL )
	{
#if defined( HAVE_AGDB_TEST_MEMORY )

		/* Test libagdb_check_file_signature_wide with malloc failing in libbfio_file_initialize
		 */
		agdb_test_malloc_attempts_before_fail = 0;

		result = libagdb_check_file_signature_wide(
		          wide_source,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;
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
#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */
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

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libagdb_check_file_signature_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_check_file_signature_file_io_handle(
     const system_character_t *source )
{
	uint8_t empty_block[ 8192 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	void *memset_result              = NULL;
	size_t source_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 empty_block,
	                 0,
	                 sizeof( uint8_t ) * 8192 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	if( source != NULL )
	{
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

		source_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#endif
		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_open(
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check file signature
		 */
		result = libagdb_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libagdb_check_file_signature_file_io_handle(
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
	if( source != NULL )
	{
		result = libbfio_handle_close(
		          file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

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
	}
	/* Test check file signature with data too small
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 1,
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

	result = libagdb_check_file_signature_file_io_handle(
	          file_io_handle,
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

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check file signature with empty block
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 8192,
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

	result = libagdb_check_file_signature_file_io_handle(
	          file_io_handle,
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

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check file signature for all supported compressed and uncompressed signatures
	 */
	{
		uint8_t signatures[ 7 ][ 8 ] = {
			{ 'M', 'E', 'M', 'O', 0x08, 0x00, 0x00, 0x00 },
			{ 'M', 'E', 'M', '0', 0x08, 0x00, 0x00, 0x00 },
			{ 'M', 'E', 'M', 0xb0, 0x08, 0x00, 0x00, 0x00 },
			{ 'M', 'A', 'M', 0x84, 0x08, 0x00, 0x00, 0x00 },
			{ 0x05, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00 },
			{ 0x0e, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00 },
			{ 0x0f, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00 } };
		uint8_t mismatch_sig[ 16 ] = {
			0x0e, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
			0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
		int sig_index = 0;

		for( sig_index = 0;
		     sig_index < 7;
		     sig_index++ )
		{
			result = agdb_test_open_file_io_handle(
			          &file_io_handle,
			          signatures[ sig_index ],
			          8,
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libagdb_check_file_signature_file_io_handle(
			          file_io_handle,
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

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
		}
		/* Test uncompressed signature with mismatching file size -> returns 0
		 */
		result = agdb_test_open_file_io_handle(
		          &file_io_handle,
		          mismatch_sig,
		          16,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_check_file_signature_file_io_handle(
		          file_io_handle,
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

		/* Test unopened memory range handle (covers internal open & close)
		 */
		result = libbfio_memory_range_initialize(
		          &file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_memory_range_set(
		          file_io_handle,
		          signatures[ 0 ],
		          8,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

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

		/* Test unopened file handle with no filename (open fails)
		 */
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_check_file_signature_file_io_handle(
		          file_io_handle,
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

		result = libbfio_handle_free(
		          &file_io_handle,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_check_file_signature_file_io_handle function with a file IO handle that fails
 * Returns 1 if successful or 0 if not
 */
int agdb_test_check_file_signature_file_io_handle_with_failing_io(
     void )
{
	uint8_t data[ 12 ]               = { 0x0e, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00 };

	agdb_test_bfio_io_handle_t io_handle;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;
	int test_number                  = 0;

	/* Initialize test
	 */
	result = agdb_test_bfio_io_handle_initialize(
	          &file_io_handle,
	          &io_handle,
	          data,
	          12,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get size failing, which must be done first since libbfio caches the size
	 */
	io_handle.get_size_fails = 1;

	result = libagdb_check_file_signature_file_io_handle(
	          file_io_handle,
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

	io_handle.get_size_fails = 0;
	io_handle.is_open        = 0;

	/* Test regular cases
	 */
	result = libagdb_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "io_handle.is_open",
	 io_handle.is_open,
	 0 );

	/* Test error cases: is open, open, read and close failing
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		io_handle.is_open                     = 0;
		io_handle.is_open_fails               = (int) ( test_number == 0 );
		io_handle.open_fails                  = (int) ( test_number == 1 );
		io_handle.number_of_reads_before_fail = ( test_number == 2 ) ? 0 : -1;
		io_handle.close_fails                 = (int) ( test_number == 3 );

		result = libagdb_check_file_signature_file_io_handle(
		          file_io_handle,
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
	io_handle.close_fails = 0;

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_AGDB_TEST_MEMORY )

/* Tests the libagdb_check_file_signature function with failing malloc
 * Returns 1 if successful or 0 if not
 */
int agdb_test_check_file_signature_with_failing_memory(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;
	int test_number          = 0;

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

	/* Test every allocation failing until the check succeeds
	 */
	for( test_number = 0;
	     test_number < 1024;
	     test_number++ )
	{
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_check_file_signature(
		          narrow_source,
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
	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libagdb_check_file_signature_wide function with failing malloc
 * Returns 1 if successful or 0 if not
 */
int agdb_test_check_file_signature_wide_with_failing_memory(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;
	int test_number          = 0;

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

	/* Test every allocation failing until the check succeeds
	 */
	for( test_number = 0;
	     test_number < 1024;
	     test_number++ )
	{
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_check_file_signature_wide(
		          wide_source,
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
	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */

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
		FILE *temp_file        = NULL;
		uint8_t temp_data[ 8 ] = { 'M', 'E', 'M', 'O', 0x08, 0x00, 0x00, 0x00 };

		temp_file = fopen(
		             "agdb_test_support_temp.agdb",
		             "wb" );

		if( temp_file != NULL )
		{
			if( fwrite(
			     temp_data,
			     1,
			     8,
			     temp_file ) == 8 )
			{
				source            = _SYSTEM_STRING( "agdb_test_support_temp.agdb" );
				created_temp_file = 1;
			}
			fclose(
			 temp_file );
		}
	}
	AGDB_TEST_RUN(
	 "libagdb_get_version",
	 agdb_test_get_version );

	AGDB_TEST_RUN(
	 "libagdb_get_access_flags_read",
	 agdb_test_get_access_flags_read );

	AGDB_TEST_RUN(
	 "libagdb_get_codepage",
	 agdb_test_get_codepage );

	AGDB_TEST_RUN(
	 "libagdb_set_codepage",
	 agdb_test_set_codepage );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	AGDB_TEST_RUN_WITH_ARGS(
	 "libagdb_check_file_signature",
	 agdb_test_check_file_signature,
	 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	AGDB_TEST_RUN_WITH_ARGS(
	 "libagdb_check_file_signature_wide",
	 agdb_test_check_file_signature_wide,
	 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	AGDB_TEST_RUN_WITH_ARGS(
	 "libagdb_check_file_signature_file_io_handle",
	 agdb_test_check_file_signature_file_io_handle,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	AGDB_TEST_RUN(
	 "libagdb_check_file_signature_file_io_handle with failing IO",
	 agdb_test_check_file_signature_file_io_handle_with_failing_io );

#if defined( HAVE_AGDB_TEST_MEMORY )

	AGDB_TEST_RUN_WITH_ARGS(
	 "libagdb_check_file_signature with failing memory",
	 agdb_test_check_file_signature_with_failing_memory,
	 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	AGDB_TEST_RUN_WITH_ARGS(
	 "libagdb_check_file_signature_wide with failing memory",
	 agdb_test_check_file_signature_wide_with_failing_memory,
	 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */

	if( created_temp_file != 0 )
	{
		remove(
		 "agdb_test_support_temp.agdb" );
	}
	return( EXIT_SUCCESS );

on_error:
	if( created_temp_file != 0 )
	{
		remove(
		 "agdb_test_support_temp.agdb" );
	}
	return( EXIT_FAILURE );
}

