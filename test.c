#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include "stringmanip.h"

void test_macro(void) {
    assert(STR_EQUAL("aris", "aris"));
    assert(STR_NOT_EQUAL("aris", "arisa"));
    printf("Test Pass\n");
}


void test_trim_whitespace_front_whitespace(void) {
    char input[] = "     Hello";
    char* actual = trim_whitespace(input);
    char* expected = "Hello";
    assert(STR_EQUAL(expected, actual));
    free(actual);
}

void test_trim_whitespace_back_whitespace(void) {
    char input[] = "Hello    ";
    char* actual = trim_whitespace(input);
    char* expected = "Hello";
    assert(STR_EQUAL(expected, actual));
    free(actual);
}

void test_trim_whitespace_front_back_whitespace(void) {
    char input[] = "   Hello    ";
    char* actual = trim_whitespace(input);
    char* expected = "Hello";
    assert(STR_EQUAL(expected, actual));
    free(actual);
}

void test_trim_whitespace_no_whitespace(void) {
    char input[] = "Hello";
    char* actual = trim_whitespace(input);
    char* expected = "Hello";
    assert(STR_EQUAL(expected, actual));
    free(actual);
}

void test_trim_whitespace(void) {
    test_trim_whitespace_front_whitespace();
    test_trim_whitespace_back_whitespace();
    test_trim_whitespace_front_back_whitespace();
    test_trim_whitespace_no_whitespace();
}


int main(void){
    test_macro();
    test_trim_whitespace();
}
