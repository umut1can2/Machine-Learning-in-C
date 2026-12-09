#include <stdio.h>
#include <stdlib.h>
#include "models/linear_regression.h"
#include "test.h"

internal test test_linreg_800_epochs(void)
{
    srand(42);

    const sz N = 200;
    const sz D = 2;

    Matrix X = matrix_alloc(N, D);
    Matrix y = matrix_alloc(N, 1);

    // 3(x1) -2(x2) + 5 
    matrix_fill_rand(X, -2.0f, 2.0f);
    for (sz i = 0; i < N; i++) {
        f32 x1 = matrix_get(X, i, 0);
        f32 x2 = matrix_get(X, i, 1);
        matrix_set(y, i, 0, 3.0f * x1 - 2.0f * x2 + 5.0f);
    }

    LinearRegression model = linreg_create(D);
    linreg_fit(&model, X, y, 0.05f, 820);

    Matrix y_pred = matrix_alloc(N, 1);
    linreg_predict(&model, y_pred, X);

    f32 w1  = matrix_get(model.W, 0, 0);
    f32 w2  = matrix_get(model.W, 1, 0);
    f32 b   = matrix_get(model.b, 0, 0);
    f32 mse = linreg_mse(y_pred, y);

    printf("w1: %.5f | w2: %.5f | b: %.5f | MSE: %.8f\n", w1, w2, b, mse);

    ASSERT_FLOAT_EQUAL(w1, 3.0f, 1e-3f);
    ASSERT_FLOAT_EQUAL(w2, -2.0f, 1e-3f);
    ASSERT_FLOAT_EQUAL(b, 5.0f, 1e-3f);
    ASSERT_FLOAT_EQUAL(mse, 0.0f, 1e-5f);

    linreg_free(&model);
    matrix_free(&X);
    matrix_free(&y);
    matrix_free(&y_pred);

    printSuccess("test for LINEAR_REGRESSION with 800 epochs.");
}

internal test test_linreg_given_epoch_size(sz epoch_size)
{
    srand(42);

    const sz N = 200;
    const sz D = 2;

    Matrix X = matrix_alloc(N, D);
    Matrix y = matrix_alloc(N, 1);

    // 12(x1) -21(x2) - 123
    matrix_fill_rand(X, -2.0f, 2.0f);
    for (sz i = 0; i < N; i++) {
        f32 x1 = matrix_get(X, i, 0);
        f32 x2 = matrix_get(X, i, 1);
        matrix_set(y, i, 0, 12.0f * x1 - 21.0f * x2 - 123.0f);
    }

    LinearRegression model = linreg_create(D);
    linreg_fit(&model, X, y, 0.05f, epoch_size);

    Matrix y_pred = matrix_alloc(N, 1);
    linreg_predict(&model, y_pred, X);

    f32 w1  = matrix_get(model.W, 0, 0);
    f32 w2  = matrix_get(model.W, 1, 0);
    f32 b   = matrix_get(model.b, 0, 0);
    f32 mse = linreg_mse(y_pred, y);

    printf("w1: %.5f | w2: %.5f | b: %.5f | MSE: %.8f\n", w1, w2, b, mse);
    
    // matrix_print(X);
    // matrix_print(y);

    linreg_free(&model);
    matrix_free(&X);
    matrix_free(&y);
    matrix_free(&y_pred);

    printSuccess("test for LINEAR_REGRESSION for given epochs.");
}

int main(void)
{
    test_linreg_800_epochs();
    test_linreg_given_epoch_size(23);
    test_linreg_given_epoch_size(79);
    test_linreg_given_epoch_size(123);

    return 0;
}