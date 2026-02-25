#ifndef STRINGMANIP_H
#define STRINGMANIP_H

#include <stddef.h>

#include <string.h>
#define STR_EQUAL(str_a, str_b) strcmp(str_a, str_b) == 0
#define STR_NOT_EQUAL(str_a, str_b) strcmp(str_a, str_b) != 0


#define STRINGMANIP_MAJOR 1
#define STRINGMANIP_MINOR 0
#define STRINGMANIP_PATCH 0


//converts the literal tokens passed as x into a string literal. Using the
//# string literal operator
#define STRINGIFY2(x) #x

//This is a forwarding macro. It exists purely to force an extra macro expansion
//step before stringification.
#define STRINGIFY(x) STRINGIFY2(x)

#define STRINGMANIP_VERSION_STRING \
    STRINGIFY(STRINGMANIP_MAJOR) "." \
    STRINGIFY(STRINGMANIP_MINOR) "." \
    STRINGIFY(STRINGMANIP_PATCH)


struct string_builder {
    char* data;
    size_t size;
    size_t capacity;
    //allocator_callback allocator;
};

/**
* Get's the version of the library
*/
const char* stringmanip_version(void);


/**
 * @brief Allocates a new string with trimmed leading and trailing whitespace 
 *
 * The caller is responsible for freeing the memory of the returned string 
 *
 * @param str The input string to be processed. Must be null-terminated.
 * @return The same string with leading and trailing whitespace removed. Returns NULL
 *         if the input string is NULL or an empty string if it only contains whitespace.
 */
char* trim_whitespace(const char* str);

/**
 * @brief Allocates a new string with escaped CR and LF characters.
 *
 * This function takes a null-terminated string and returns a new struct string
 * where all newline ('\n') and carriage return ('\r') characters are replaced with
 * their escaped representations ("\\n" and "\\r").
 *
 * The caller is responsible for freeing the memory of the returned string 
 *
 * @param input The input string to be processed. Must be null-terminated.
 * @return A struct string with newline and carriage return characters escaped.
 */
char* escape_crlf(const char* str);


/**
* Calculates the length of an escaped string from the input string. If the input
* string does not contain escapable characters then the calculated length will
* be the same as the original string.
*
* @param input The string for which the escaped length will the calculated
*/
size_t calculate_escaped_length(const char* input);


#endif
