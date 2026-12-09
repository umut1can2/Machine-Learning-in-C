#include <stdio.h>
#include <stdlib.h>
#include "../include/matrix.h"
#include "../include/mem.h"
#include <assert.h>

Matrix matrix_alloc(sz rows, sz cols)
{
    return (Matrix){
        .cols = cols,
        .rows = rows,
        .data = uALLOC(f32, (rows * cols))
    };
}

v matrix_free(Matrix* matrix)
{
    if(!matrix)
        return;
        
    free(matrix->data);
    matrix->rows = 0;
    matrix->cols = 0;
    matrix->data = NULL;
}

f32 matrix_get(const Matrix matrix, sz row, sz col)
{
    assert((row < matrix.rows) && (col < matrix.cols));

    return matrix.data[(row * matrix.cols) + col];
}

v matrix_set(Matrix matrix, sz row, sz col, f32 val)
{
    assert( (row < matrix.rows) && (col < matrix.cols) );

    matrix.data[(row * matrix.cols) + col] = val;
}

v matrix_fill(Matrix matrix, f32 val)
{
    assert(matrix.data != NULL);

    sz j = 0;
    sz size = (matrix.cols * matrix.rows); /* -O0 */
    for(; j < size; j++)
        matrix.data[j] = val;
}

v matrix_print(Matrix matrix)
{
    assert(matrix.data != NULL);

    sz j = 0;
    sz size = matrix.rows * matrix.cols;
    for(; j < size; j++)
    {
        printf("%8.4f", matrix.data[j]);
        
        if((j+1)%matrix.cols == 0) printf("\n");
    }
    printf("\n");
}

v matrix_add(Matrix dst, Matrix A, Matrix B)
{
    assert(dst.data != NULL);
    assert(A.data != NULL);
    assert(B.data != NULL);
    assert((dst.rows == A.rows) && (dst.cols == A.cols));
    assert((dst.rows == B.rows) && (dst.cols == B.cols));

    sz j = 0;
    sz size = dst.cols * dst.rows;
    for(; j < size; j++)
    {
        dst.data[j] = A.data[j] + B.data[j];
    }
}

v matrix_sub(Matrix dst, Matrix A, Matrix B)
{
    assert(dst.data != NULL);
    assert(A.data != NULL);
    assert(B.data != NULL);
    assert((dst.rows == A.rows) && (dst.cols == A.cols));
    assert((dst.rows == B.rows) && (dst.cols == B.cols));

    sz j = 0;
    sz size = dst.cols * dst.rows;
    for(; j < size; j++)
    {
        dst.data[j] = A.data[j] - B.data[j];
    }
}

v matrix_scale(Matrix dst, Matrix A, f32 scale_factor)
{
    assert(dst.data != NULL);
    assert(A.data != NULL);
    assert((dst.rows == A.rows) && (dst.cols == A.cols));

    sz j = 0;
    sz size = dst.cols * dst.rows;
    for(; j < size; j++)
    {
        dst.data[j] = A.data[j] * scale_factor;
    }
}

v matrix_hadamard(Matrix dst, Matrix A, Matrix B)
{
    assert(dst.data != NULL);
    assert(A.data != NULL);
    assert(B.data != NULL);
    assert((dst.rows == A.rows) && (dst.cols == A.cols));
    assert((dst.rows == B.rows) && (dst.cols == B.cols));

    sz j = 0;
    sz size = dst.cols * dst.rows;
    for(; j < size; j++)
    {
        dst.data[j] = A.data[j] * B.data[j];
    }
}

/*
    L1 Cache optimized transpose
*/
#define TRANSPOSE_BLOCK 16
v matrix_transpose(Matrix dst, Matrix A)
{
    assert(dst.data != NULL && A.data != NULL);
    assert(dst.data != A.data);
    assert(dst.rows == A.cols && dst.cols == A.rows);

    for (sz i = 0; i < A.rows; i += TRANSPOSE_BLOCK) {
        for (sz j = 0; j < A.cols; j += TRANSPOSE_BLOCK) {

            sz max_i = (i + TRANSPOSE_BLOCK < A.rows) ? (i + TRANSPOSE_BLOCK) : A.rows;
            sz max_j = (j + TRANSPOSE_BLOCK < A.cols) ? (j + TRANSPOSE_BLOCK) : A.cols;

            for (sz bi = i; bi < max_i; bi++) {
                for (sz bj = j; bj < max_j; bj++) {
                    dst.data[bj * dst.cols + bi] = A.data[bi * A.cols + bj];
                }
            }
        }
    }
}
/*
    Cache optimised matrix multiplication 
*/
v matrix_mul(Matrix dst, Matrix A, Matrix B)
{
    assert(dst.data != NULL && A.data != NULL && B.data != NULL);
    assert(dst.data != A.data && dst.data != B.data); 
    assert(A.cols == B.rows);
    assert(dst.rows == A.rows && dst.cols == B.cols);

    matrix_zeros(dst);
    for (sz i = 0; i < A.rows; i++) {
        f32 *dst_row = &dst.data[i * dst.cols];

        for (sz k = 0; k < A.cols; k++) {
            register f32 a_ik = A.data[i * A.cols + k];
            const f32 *b_row = &B.data[k * B.cols];

            for (sz j = 0; j < B.cols; j++) {
                dst_row[j] += a_ik * b_row[j];
            }
        }
    }
}

v matrix_map(Matrix dst, Matrix A, MatrixMapFunction fn)
{
    assert((dst.data != NULL) && (A.data != NULL) && (fn != NULL));
    assert( (dst.rows == A.rows ) && (dst.cols == A.cols) );

    sz size = A.cols * A.rows;
    sz i = 0;
    for(; i < size; i++)
        dst.data[i] = fn(A.data[i]);
}

v matrix_fill_rand(Matrix dst, f32 min, f32 max)
{
    assert(dst.data != NULL);
    assert(max >= min);

    sz size = dst.rows * dst.cols;
    f32 range = max - min;

    for (sz i = 0; i < size; i++) {
        f32 norm = (f32)rand() / (f32)RAND_MAX; // [0.0f, 1.0f]
        dst.data[i] = min + norm * range;
    }
}

f32 matrix_sum(Matrix A)
{
    assert(A.data != NULL);

    f32 total = 0.0f;

    sz size = A.rows*A.cols;
    for(sz i = 0; i < size; i++)
        total += A.data[i];

    return total;
}

v matrix_add_row(Matrix dst, Matrix A, Matrix row_vector)
{
    assert(dst.data != NULL && A.data != NULL && row_vector.data != NULL);
    assert((dst.rows == A.rows) && (dst.cols == A.cols));
    assert((row_vector.rows == 1) && (row_vector.cols == A.cols));

    for(sz i = 0; i < A.rows; i++)
        for(sz j = 0; j < A.cols; j++)
            dst.data[(i * A.cols) + j] = A.data[(i * A.cols) + j] + row_vector.data[j];
}