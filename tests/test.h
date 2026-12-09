#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "matrix.h"
#define ANSI_GREEN "\033[0;32m"
#define ANSI_RED   "\033[0;31m"
#define ANSI_RESET "\033[0m"

/* for comparison floats we need epsilon */
#define ASSERT_FLOAT_EQUAL(actual, expected, tol) \
    assert(fabsf((actual) - (expected)) < (tol))

#define internal static
typedef void test;

internal v printSuccess(const char* c)
{
    printf(ANSI_GREEN "[COMPLETED SUCCESSFULLY!]" ANSI_RESET " %s\n", c);
}