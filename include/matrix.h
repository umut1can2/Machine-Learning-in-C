#ifndef __MATRIX_H__
#define __MATRIX_H__
#include "generic_types.h"

typedef struct
{
    sz rows;
    sz cols;
    f32 *data;
} Matrix;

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

static inline v matrix_zeros(Matrix matrix)
{
    matrix_fill(matrix, 0.0f);
}

static inline v matrix_ones(Matrix matrix)
{
    matrix_fill(matrix, 1.0f);
}

#endif