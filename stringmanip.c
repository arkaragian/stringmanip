#include "stringmanip.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char* stringmanip_version(void) {
    return STRINGMANIP_VERSION_STRING;
}

char* trim_whitespace (const char* str) {
    if (str == 0 || str[0] == '\0') {
        return 0;
    }

    //Strlen does not include the null character
    size_t len    = strlen (str);

    // Front and back pointers. We will modify those. Thus we need to cast the
    // const to non const
    char*  frontp = (char*)str;
    char*  endp   = (char*)str + len - 1;

    /* Move the front and back pointers to address the first non-whitespace
     * characters from each end.*/

    //FIrst move the front pointer until we no longer have whitespace
    while (isspace ((unsigned char)*frontp)) {
        //printf ("Front pointer %p\n", (void*)frontp);
        ++frontp;
    }
    //printf ("Front pointer %p\n", (void*)frontp);

    //If we have not reached the end
    if (endp >= frontp) {
        //Move the end pointer backwards untill we find non whitespace or
        //we reach the start.
        while (isspace ((unsigned char)*(endp)) && endp != frontp) {
            endp--;
        }
    }

    //We add 1 becasuse c is zero indexed
    size_t new_len = endp - frontp + 1;

    char* new_str = malloc(sizeof(char)*(new_len+1));
    memcpy(new_str, frontp, new_len);
    new_str[new_len] = '\0';

    return new_str;

}

char* escape_crlf (const char* input) {

    size_t new_length = calculate_escaped_length (input);

    //Allocate memory for the new string
    char* result = (char*)malloc (new_length * sizeof (char));

    if (result == 0) {
        fprintf (stderr, "Memory allocation failed\n");
        return 0;
    }

    //Copy the original string to the new string, escaping \r and \n characters
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] == '\r') {
            result[j++] = '\\';
            result[j++] = 'r';
        } else if (input[i] == '\n') {
            result[j++] = '\\';
            result[j++] = 'n';
        } else {
            result[j++] = input[i];
        }
    }

    //Null terminate the new string
    result[j] = '\0';

    return result;
}


size_t calculate_escaped_length (const char* input) {
    size_t new_length = 0;

    //Calculate the length of the new string (accounting for
    //extra characters for escape sequences)
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] == '\r' || input[i] == '\n') {
            new_length += 2;   //For escaped characters
        } else {
            new_length += 1;
        }
    }
    new_length += 1;   //For the null terminator
    return new_length;
}
