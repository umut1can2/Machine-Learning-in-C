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