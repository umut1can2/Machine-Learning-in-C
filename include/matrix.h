#ifndef __MATRIX_H__
#define __MATRIX_H__
#include "generic_types.h"
#include <string.h>
#include <assert.h>

typedef struct
{
    sz rows;
    sz cols;
    f32 *data;
} Matrix;

typedef f32(*MatrixMapFunction)(f32);

Matrix matrix_alloc(sz rows, sz cols);
v matrix_free(Matrix* matrix);
f32 matrix_get(const Matrix matrix, sz row, sz col);
v matrix_set(Matrix matrix, sz row, sz col, f32 val);
v matrix_fill(Matrix matrix, f32 val);
v matrix_print(Matrix matrix);
v matrix_add(Matrix dst, Matrix A, Matrix B);
v matrix_sub(Matrix dst, Matrix A, Matrix B);
v matrix_scale(Matrix dst, Matrix A, f32 scale_factor);
v matrix_hadamard(Matrix dst, Matrix A, Matrix B);
v matrix_transpose(Matrix dst, Matrix A);
v matrix_mul(Matrix dst, Matrix A, Matrix B);
v matrix_map(Matrix dst, Matrix A, MatrixMapFunction fn);
v matrix_fill_rand(Matrix dst, f32 min, f32 max);
f32 matrix_sum(Matrix A);
v matrix_add_row(Matrix dst, Matrix A, Matrix row_vector);
/* optimized */
static inline v matrix_zeros(Matrix matrix)
{
    assert(matrix.data != NULL);
    memset(matrix.data, 0, matrix.rows * matrix.cols * sizeof(f32));
}

static inline v matrix_ones(Matrix matrix)
{
    matrix_fill(matrix, 1.0f);
}

#endif