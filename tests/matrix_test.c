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

internal test test_add_and_sub(v)
{
    Matrix A = matrix_alloc(4, 4);
    Matrix B = matrix_alloc(A.rows, A.cols);
    Matrix C = matrix_alloc(A.rows, A.cols);

    matrix_fill(A, 3.14);
    matrix_fill(B, 2.71);

    matrix_add(C, A, B);

    for(sz j = 0; j < A.rows; j++)
    {
        for(sz k = 0; k < A.cols; k++)
        {
            ASSERT_FLOAT_EQUAL(matrix_get(C, j, k), (3.14f + 2.71f));
        }
    }

    // in place update A = A - B
    matrix_sub(A, A, B);
    for(sz j = 0; j < A.rows; j++)
    {
        for(sz k = 0; k < A.cols; k++)
        {
            ASSERT_FLOAT_EQUAL(matrix_get(A, j, k), (3.14f - 2.71f));
        }
    }

    matrix_free(&A);
    matrix_free(&B);
    matrix_free(&C);

    printSuccess("test for ADD and SUB.");
}

internal test test_scale_and_hadamard()
{
    Matrix A = matrix_alloc(3, 3);
    Matrix B = matrix_alloc(A.rows, A.cols);
    
    matrix_ones(A);
    matrix_scale(A, A, 4); // in place update

    for(sz j = 0; j < A.rows; j++)
        for(sz k = 0; k < A.cols; k++)
            ASSERT_FLOAT_EQUAL(matrix_get(A, j, k), 4.0f);

    matrix_ones(B);
    matrix_scale(B, B, 2);

    matrix_hadamard(A, A, B);
    for(sz j = 0; j < A.rows; j++)
        for(sz k = 0; k < A.cols; k++)
            ASSERT_FLOAT_EQUAL(matrix_get(A, j, k), 8.0f);

    printSuccess("test for SCALE and HADAMARD.");

}

internal test test_transpose(v)
{
    // 1. Küçük dikdörtgen matris (2x3 -> 3x2)
    Matrix A = matrix_alloc(2, 3);
    Matrix AT = matrix_alloc(3, 2);

    f32 val = 1.0f;
    for (sz i = 0; i < A.rows; i++) {
        for (sz j = 0; j < A.cols; j++) {
            matrix_set(A, i, j, val++);
        }
    }

    matrix_transpose(AT, A);

    for (sz i = 0; i < A.rows; i++) {
        for (sz j = 0; j < A.cols; j++) {
            ASSERT_FLOAT_EQUAL(matrix_get(AT, j, i), matrix_get(A, i, j));
        }
    }

    // 2. TRANSPOSE_BLOCK (16) sınırını aşan kırpma (edge-case) testi (19x23 -> 23x19)
    Matrix B = matrix_alloc(19, 23);
    Matrix BT = matrix_alloc(23, 19);

    for (sz i = 0; i < B.rows; i++) {
        for (sz j = 0; j < B.cols; j++) {
            matrix_set(B, i, j, (f32)(i * 100 + j));
        }
    }

    matrix_transpose(BT, B);

    for (sz i = 0; i < B.rows; i++) {
        for (sz j = 0; j < B.cols; j++) {
            ASSERT_FLOAT_EQUAL(matrix_get(BT, j, i), matrix_get(B, i, j));
        }
    }

    matrix_free(&A);
    matrix_free(&AT);
    matrix_free(&B);
    matrix_free(&BT);
    printSuccess("test for TRANSPOSE.");
}

internal test test_mul(v)
{
    Matrix A = matrix_alloc(2, 3);
    Matrix B = matrix_alloc(3, 2);
    Matrix C = matrix_alloc(2, 2);

    matrix_set(A, 0, 0, 1.0f); matrix_set(A, 0, 1, 2.0f); matrix_set(A, 0, 2, 3.0f);
    matrix_set(A, 1, 0, 4.0f); matrix_set(A, 1, 1, 5.0f); matrix_set(A, 1, 2, 6.0f);

    matrix_set(B, 0, 0, 7.0f);  matrix_set(B, 0, 1, 8.0f);
    matrix_set(B, 1, 0, 9.0f);  matrix_set(B, 1, 1, 10.0f);
    matrix_set(B, 2, 0, 11.0f); matrix_set(B, 2, 1, 12.0f);

    matrix_fill(C, 999.0f);
    matrix_mul(C, A, B);
    ASSERT_FLOAT_EQUAL(matrix_get(C, 0, 0), 58.0f);
    ASSERT_FLOAT_EQUAL(matrix_get(C, 0, 1), 64.0f);
    ASSERT_FLOAT_EQUAL(matrix_get(C, 1, 0), 139.0f);
    ASSERT_FLOAT_EQUAL(matrix_get(C, 1, 1), 154.0f);

    Matrix M = matrix_alloc(3, 3);
    Matrix I = matrix_alloc(3, 3);
    Matrix Out = matrix_alloc(3, 3);

    matrix_zeros(I);
    for (sz i = 0; i < 3; i++) {
        matrix_set(I, i, i, 1.0f);
        for (sz j = 0; j < 3; j++) {
            matrix_set(M, i, j, (f32)(i * 3 + j + 1));
        }
    }

    matrix_mul(Out, M, I);
    for (sz i = 0; i < 3; i++) {
        for (sz j = 0; j < 3; j++) {
            ASSERT_FLOAT_EQUAL(matrix_get(Out, i, j), matrix_get(M, i, j));
        }
    }

    matrix_free(&A);
    matrix_free(&B);
    matrix_free(&C);
    matrix_free(&M);
    matrix_free(&I);
    matrix_free(&Out);
    printSuccess("test for MUL.");
}

internal f32 test_square(f32 val) { return (val * val); }

internal test test_map()
{
    Matrix dst = matrix_alloc(3, 3);
    Matrix A = matrix_alloc(3, 3);

    f32 vals[] = {
        3.0f, 2.0f, 5.0f,
        -2.0f, 4.0f, 2.71f,
        0.0f, 8.01f, -9.0f
    };

    sz size = A.cols * A.rows;
    sz i = 0;
    for(; i < size; i++)
        A.data[i] = vals[i];

    matrix_map(dst, A, test_square);

    for(i = 0; i < A.rows; i++)
        for(sz j = 0; j < A.cols; j++)
            ASSERT_FLOAT_EQUAL(matrix_get(dst, i, j), test_square(vals[(i * A.cols) + j]));
    
    matrix_free(&dst);
    matrix_free(&A);
    printSuccess("test for MatrixMapFn.");
}

internal test test_sum(v)
{
    Matrix A = matrix_alloc(2, 3);
    f32 vals[6] = { 1.5f, -2.0f, 3.5f, 4.0f, -1.0f, 6.0f };
    for (sz i = 0; i < 6; i++) {
        A.data[i] = vals[i];
    }
    ASSERT_FLOAT_EQUAL(matrix_sum(A), 12.0f);
    matrix_zeros(A);
    ASSERT_FLOAT_EQUAL(matrix_sum(A), 0.0f);

    matrix_free(&A);
    printSuccess("test for SUM.");
}

internal test test_add_row(v)
{
    Matrix A   = matrix_alloc(3, 2);
    Matrix row = matrix_alloc(1, 2);
    Matrix dst = matrix_alloc(3, 2);

    f32 a_vals[6] = {
        10.0f, 20.0f,
        30.0f, 40.0f,
        50.0f, 60.0f
    };
    for (sz i = 0; i < 6; i++) {
        A.data[i] = a_vals[i];
    }

    row.data[0] = 1.5f;
    row.data[1] = -2.5f;

    matrix_add_row(dst, A, row);

    ASSERT_FLOAT_EQUAL(matrix_get(dst, 0, 0), 11.5f);
    ASSERT_FLOAT_EQUAL(matrix_get(dst, 0, 1), 17.5f);
    ASSERT_FLOAT_EQUAL(matrix_get(dst, 1, 0), 31.5f);
    ASSERT_FLOAT_EQUAL(matrix_get(dst, 1, 1), 37.5f);
    ASSERT_FLOAT_EQUAL(matrix_get(dst, 2, 0), 51.5f);
    ASSERT_FLOAT_EQUAL(matrix_get(dst, 2, 1), 57.5f);

    matrix_add_row(A, A, row);
    for (sz i = 0; i < 6; i++) {
        ASSERT_FLOAT_EQUAL(A.data[i], dst.data[i]);
    }

    matrix_free(&A);
    matrix_free(&row);
    matrix_free(&dst);
    printSuccess("test for ADD_ROW.");
}

int main(v)
{
    test_alloc_and_free();
    test_get_and_set();
    test_fill_zeros_and_ones();
    test_add_and_sub();
    test_scale_and_hadamard();
    test_transpose();
    test_mul();
    test_map();
    test_sum();
    test_add_row();

    printf("ALL TESTS ARE COMPLETED.\n");
    return 0;
}