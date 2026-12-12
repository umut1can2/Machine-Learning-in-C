#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "models/logistic_regression.h"
#include "test.h"

internal test test_logreg_800_epochs(void)
{
    srand(42);

    const sz N = 200;
    const sz D = 2;

    Matrix X = matrix_alloc(N, D);
    Matrix y = matrix_alloc(N, 1);

    // 3(x1) - 2(x2) > 0
    matrix_fill_rand(X, -2.0f, 2.0f);
    for (sz i = 0; i < N; i++) {
        f32 x1 = matrix_get(X, i, 0);
        f32 x2 = matrix_get(X, i, 1);
        matrix_set(y, i, 0, ((3.0f * x1 - 2.0f * x2) > 0.0f) ? 1.0f : 0.0f);
    }

    LogisticRegression model = logreg_create(D);
    logreg_fit(&model, X, y, 0.5f, 820);

    Matrix y_pred = matrix_alloc(N, 1);
    logreg_predict(&model, y_pred, X);

    f32 w1  = matrix_get(model.W, 0, 0);
    f32 w2  = matrix_get(model.W, 1, 0);
    f32 b   = matrix_get(model.b, 0, 0);
    f32 bce = logreg_bce(y_pred, y);

    printf("w1: %.5f | w2: %.5f | b: %.5f | BCE: %.8f\n", w1, w2, b, bce);


    sz correct = 0;
    for (sz i = 0; i < N; i++) {
        f32 pred_cls = matrix_get(y_pred, i, 0) >= 0.5f ? 1.0f : 0.0f;
        if (pred_cls == matrix_get(y, i, 0)) correct++;
    }
    f32 accuracy = (f32)correct / (f32)N;
    printf("Accuracy: %.2f%%\n", accuracy * 100.0f);
    assert(accuracy >= 0.98f);

    logreg_free(&model);
    matrix_free(&X);
    matrix_free(&y);
    matrix_free(&y_pred);

    printSuccess("test for LOGISTIC_REGRESSION with 800 epochs.");
}

internal test test_logreg_given_epoch_size(sz epoch_size)
{
    srand(42);

    const sz N = 200;
    const sz D = 2;

    Matrix X = matrix_alloc(N, D);
    Matrix y = matrix_alloc(N, 1);

    // 12(x1) - 21(x2) > 0
    matrix_fill_rand(X, -2.0f, 2.0f);
    for (sz i = 0; i < N; i++) {
        f32 x1 = matrix_get(X, i, 0);
        f32 x2 = matrix_get(X, i, 1);
        matrix_set(y, i, 0, ((12.0f * x1 - 21.0f * x2) > 0.0f) ? 1.0f : 0.0f);
    }

    LogisticRegression model = logreg_create(D);
    logreg_fit(&model, X, y, 0.5f, epoch_size);

    Matrix y_pred = matrix_alloc(N, 1);
    logreg_predict(&model, y_pred, X);

    f32 w1  = matrix_get(model.W, 0, 0);
    f32 w2  = matrix_get(model.W, 1, 0);
    f32 b   = matrix_get(model.b, 0, 0);
    f32 bce = logreg_bce(y_pred, y);

    printf("w1: %.5f | w2: %.5f | b: %.5f | BCE: %.8f\n", w1, w2, b, bce);

    sz correct = 0;
    for (sz i = 0; i < N; i++) {
        f32 pred_cls = matrix_get(y_pred, i, 0) >= 0.5f ? 1.0f : 0.0f;
        if (pred_cls == matrix_get(y, i, 0)) correct++;
    }
    f32 accuracy = (f32)correct / (f32)N;
    printf("Accuracy: %.2f%%\n", accuracy * 100.0f);
    assert(accuracy >= 0.98f);

    logreg_free(&model);
    matrix_free(&X);
    matrix_free(&y);
    matrix_free(&y_pred);
    char msg[128];
    snprintf(msg, sizeof(msg), "test for LOGISTIC REGRESSION for %zu epochs.", epoch_size);
    printSuccess(msg);
}

int main(void)
{
    test_logreg_800_epochs();
    test_logreg_given_epoch_size(23);
    test_logreg_given_epoch_size(79);
    test_logreg_given_epoch_size(123);

    return 0;
}