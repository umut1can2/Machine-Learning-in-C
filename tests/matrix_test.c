#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "matrix.h"
#define ANSI_GREEN "\033[0;32m"
#define ANSI_RED   "\033[0;31m"
#define ANSI_RESET "\033[0m"

/* for comparison floats we need epsilon */
#define EPS 1e-5f
#define ASSERT_FLOAT_EQUAL(actual, expected) \
    assert(fabsf((actual) - (expected)) < EPS)

#define internal static
typedef void test;
internal v printSuccess(const char* c)
{
    printf(ANSI_GREEN "[COMPLETED SUCCESSFULLY!]" ANSI_RESET " %s\n", c);
}
internal test test_alloc_and_free(v)
{
    Matrix m = matrix_alloc(3, 4);

    assert(m.rows == 3);
    assert(m.cols == 4);
    assert(m.data != NULL);

    matrix_free(&m);

    assert(m.data == NULL);
    assert(m.cols == 0);
    assert(m.rows == 0);

    printSuccess("test for alloc and malloc.");
}

internal test test_get_and_set(v)
{
    Matrix matrix= matrix_alloc(4, 4);
    
    matrix_set(matrix, 0, 1, 3.14);
    matrix_set(matrix, 3, 2, 2.71);
    matrix_set(matrix, 2, 1, -42.3);

    ASSERT_FLOAT_EQUAL(matrix_get(matrix, 0, 1), 3.14f);
    ASSERT_FLOAT_EQUAL(matrix_get(matrix, 3, 2), 2.71f);
    ASSERT_FLOAT_EQUAL(matrix_get(matrix, 2, 1), -42.3f);

    matrix_free(&matrix);
    printSuccess("test for GET and SET.");
}

internal test test_fill_zeros_and_ones(v)
{
    Matrix matrix = matrix_alloc(5, 7);

    matrix_zeros(matrix);
    for(sz z = 0; z < matrix.rows; z++){
        for (sz k = 0; k < matrix.cols; k++)
            ASSERT_FLOAT_EQUAL(matrix_get(matrix, z, k), 0.0f);
    }

    matrix_ones(matrix);
    for(sz z = 0; z < matrix.rows; z++){
        for (sz k = 0; k < matrix.cols; k++)
            ASSERT_FLOAT_EQUAL(matrix_get(matrix, z, k), 1.0f);
    }

    matrix_fill(matrix, 2.71);
    for(sz z = 0; z < matrix.rows; z++){
        for (sz k = 0; k < matrix.cols; k++)
            ASSERT_FLOAT_EQUAL(matrix_get(matrix, z, k), 2.71f);
    }

    matrix_free(&matrix);
    printSuccess("test for fill, zeros and ones.");
}

int main(v)
{
    test_alloc_and_free();
    test_get_and_set();
    test_fill_zeros_and_ones();

    printf("ALL TESTS ARE COMPLETED.\n");
    return 0;
}