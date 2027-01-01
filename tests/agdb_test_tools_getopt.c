/*
 * Tools getopt functions test program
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

#if defined( HAVE_STRING_H ) || defined( WINAPI )
#include <string.h>
#endif

#include "agdb_test_libcerror.h"
#include "agdb_test_macros.h"
#include "agdb_test_memory.h"
#include "agdb_test_unused.h"

#include "../agdbtools/agdbtools_getopt.h"

/* Tests the agdbtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_getopt_get_options_string(
     void )
{
	agdbtools_option_t options[ ] = {
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output to stderr" },
		{ 'V', NULL, "print version" },
		{ 0, "source", "the source file" },
	};

	agdbtools_option_t options_with_argument[ ] = {
		{ 'c', "codepage", "codepage of ASCII strings" },
	};

	system_character_t options_string[ 32 ] = { 0 };
	size_t options_string_index             = 0;
	int result                              = 0;

	/* Test regular cases
	 */
	result = agdbtools_getopt_get_options_string(
	          options,
	          4,
	          options_string,
	          32 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_index = system_string_length(
	                         options_string );

	AGDB_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_index",
	 options_string_index,
	 (size_t) 3 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "hvV" ),
	          3 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = agdbtools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          32 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = agdbtools_getopt_get_options_string(
	          options,
	          4,
	          NULL,
	          32 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = agdbtools_getopt_get_options_string(
	          options,
	          4,
	          options_string,
	          2 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test an option with an argument, with an options string that is too small
	 * for the identifier, the separator and the end of string character
	 */
	for( options_string_index = 0;
	     options_string_index < 3;
	     options_string_index++ )
	{
		options_string[ options_string_index ] = (system_character_t) 'z';

		result = agdbtools_getopt_get_options_string(
		          options_with_argument,
		          1,
		          options_string,
		          options_string_index );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		/* Nothing is written beyond the size of the options string
		 */
		AGDB_TEST_ASSERT_EQUAL_INT(
		 "options_string[ options_string_index ]",
		 (int) options_string[ options_string_index ],
		 (int) 'z' );
	}
	result = agdbtools_getopt_get_options_string(
	          options_with_argument,
	          1,
	          options_string,
	          3 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "c:" ),
	          3 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the agdbtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_getopt_wrapped_fprint(
     void )
{
	const char *text = \
		"The quick brown fox jumps over the lazy dog.";

	FILE *stream       = NULL;
	size_t text_length = 0;

	text_length = narrow_string_length(
	               text );

	/* Test invocation of function only
	 */
	stream = file_stream_open(
	          "agdb_test_tools_getopt.log",
	          FILE_STREAM_OPEN_WRITE );

	if( stream == NULL )
	{
		return( 0 );
	}
	agdbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 "",
	 text,
	 text_length );

	agdbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 3,
	 "\t",
	 text,
	 text_length );

	/* Test invocation with NULL arguments
	 */
	agdbtools_getopt_wrapped_fprint(
	 NULL,
	 40,
	 0,
	 "",
	 text,
	 text_length );

	agdbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 "",
	 NULL,
	 0 );

	agdbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 NULL,
	 text,
	 text_length );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Tests the agdbtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_getopt_usage_fprint(
     void )
{
	agdbtools_option_t options[ ] = {
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output to stderr" },
		{ 'V', NULL, "print version" },
		{ 0, "source", "the source file" },
	};

	const char *description = \
		"Use agdbinfo to determine information about a Windows SuperFetch database file.";

	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = file_stream_open(
	          "agdb_test_tools_getopt.log",
	          FILE_STREAM_OPEN_WRITE );

	if( stream == NULL )
	{
		return( 0 );
	}
	agdbtools_getopt_usage_fprint(
	 stream,
	 "agdbinfo",
	 description,
	 options,
	 4 );

	agdbtools_getopt_usage_fprint(
	 stream,
	 "agdbinfo",
	 NULL,
	 options,
	 4 );

	/* Test invocation with NULL arguments
	 */
	agdbtools_getopt_usage_fprint(
	 NULL,
	 "agdbinfo",
	 description,
	 options,
	 4 );

	agdbtools_getopt_usage_fprint(
	 stream,
	 NULL,
	 description,
	 options,
	 4 );

	agdbtools_getopt_usage_fprint(
	 stream,
	 "agdbinfo",
	 description,
	 NULL,
	 4 );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Tests the agdbtools_getopt_usage_fprint function with options that require line wrapping
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_getopt_usage_fprint_wrapped(
     void )
{
	agdbtools_option_t options[ ] = {
		{ 'a', "first_argument_name_of_some_length", "the first" },
		{ 'b', "second_argument_name_of_some_length", "the second" },
		{ 'c', "x", "the third" },
		{ 0, "positional_argument_with_a_name_that_is_longer_than_a_line_of_eighty_characters", "the source" },
	};
	agdbtools_option_t flag_options[ ] = {
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose" },
	};
	char output[ 1024 ];

	FILE *stream      = NULL;
	size_t read_count = 0;
	int result        = 0;

	stream = file_stream_open(
	          "agdb_test_tools_getopt.log",
	          FILE_STREAM_OPEN_WRITE );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	agdbtools_getopt_usage_fprint(
	 stream,
	 "agdbinfo",
	 NULL,
	 options,
	 4 );

	/* A program name so long that the options without an argument do not fit on the first line
	 */
	agdbtools_getopt_usage_fprint(
	 stream,
	 "a_program_name_that_is_so_long_that_the_options_do_not_fit_on_the_line",
	 NULL,
	 flag_options,
	 2 );

	result = file_stream_close(
	          stream );

	stream = NULL;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Read the output in text mode so that end of line characters are the same on all platforms
	 */
	stream = file_stream_open(
	          "agdb_test_tools_getopt.log",
	          FILE_STREAM_OPEN_READ );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	read_count = file_stream_read(
	              stream,
	              output,
	              1023 );

	output[ read_count ] = 0;

	result = file_stream_close(
	          stream );

	stream = NULL;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* The second option with an argument and the positional argument are on a new line,
	 * the third option fits on the line of the second
	 */
	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "usage",
	 strstr(
	  output,
	  "Usage: agdbinfo [ -a first_argument_name_of_some_length ]\n"
	  "                [ -b second_argument_name_of_some_length ] [ -c x ]\n"
	  "                positional_argument_with_a_name_that_is_longer_than_a_line_of_eighty_characters\n\n" ) );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "usage",
	 strstr(
	  output,
	  "Usage: a_program_name_that_is_so_long_that_the_options_do_not_fit_on_the_line\n"
	  "                                                                              [ -hv ]\n\n" ) );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	return( 0 );
}

#if !defined( HAVE_GETOPT )

/* Tests the agdbtools_getopt function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_getopt(
     void )
{
	system_character_t options_string[]    = _SYSTEM_STRING( "hvc:" );
	system_character_t *argument_values[ ] = {
		_SYSTEM_STRING( "agdb_test_tools_getopt" ),
		_SYSTEM_STRING( "-h" ),
		_SYSTEM_STRING( "-v" ),
		_SYSTEM_STRING( "-c" ),
		_SYSTEM_STRING( "value" ),
		_SYSTEM_STRING( "-x" ),
		_SYSTEM_STRING( "non_option" ),
	};

	system_character_t *result_string = NULL;
	system_integer_t option           = 0;

	/* Test regular cases
	 */
	optind = 1;

	option = agdbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) 'h' );

	option = agdbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) 'v' );

	option = agdbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) 'c' );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "optarg",
	 optarg );

	if( optarg != NULL )
	{
		result_string = system_string_search_string(
		              optarg,
		              _SYSTEM_STRING( "value" ),
		              system_string_length(
		                      optarg ) );

		AGDB_TEST_ASSERT_IS_NOT_NULL(
		 "result_string",
		 result_string );
	}
	/* Test the unknown option and the non option argument
	 */
	option = agdbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) '?' );

	option = agdbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* !defined( HAVE_GETOPT ) */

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
	 "agdbtools_getopt_get_options_string",
	 agdb_test_tools_getopt_get_options_string );

	AGDB_TEST_RUN(
	 "agdbtools_getopt_wrapped_fprint",
	 agdb_test_tools_getopt_wrapped_fprint );

	AGDB_TEST_RUN(
	 "agdbtools_getopt_usage_fprint",
	 agdb_test_tools_getopt_usage_fprint );

	AGDB_TEST_RUN(
	 "agdbtools_getopt_usage_fprint with line wrapping",
	 agdb_test_tools_getopt_usage_fprint_wrapped );

#if !defined( HAVE_GETOPT )

	AGDB_TEST_RUN(
	 "agdbtools_getopt",
	 agdb_test_tools_getopt );

#endif /* !defined( HAVE_GETOPT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
