#include "models/logistic_regression.h"
#include <math.h>

static inline f32 helper_sigmoid(f32 z)
{
    if (z >= 0.0f) {
        return 1.0f / (1.0f + expf(-z));
    } else {
        f32 ez = expf(z);
        return ez / (1.0f + ez);
    }
}

LogisticRegression logreg_create(sz feature_count)
{
    assert( feature_count > 0 );

    LogisticRegression logreg;
    logreg.sz_feature = feature_count;

    logreg.W = matrix_alloc(logreg.sz_feature, 1);
    matrix_fill_rand(logreg.W, -0.1f, 0.1f);
    logreg.b = matrix_alloc(1, 1);
    matrix_zeros(logreg.b);

    return logreg;
}

v logreg_free(LogisticRegression *logreg)
{
    assert(logreg != NULL);
    
    matrix_free(&logreg->W);
    matrix_free(&logreg->b);
    logreg->sz_feature = 0;
}

v logreg_predict(const LogisticRegression *model, Matrix out, Matrix X)
{
    assert(model != NULL);
    assert(out.data != NULL && X.data != NULL);
    assert(X.cols == model->sz_feature);
    assert(out.rows == X.rows && out.cols == 1);

    matrix_mul(out, X, model->W);
    matrix_add_row(out, out, model->b);
    matrix_map(out, out, helper_sigmoid);
}

static inline f32 helper_matrix_log(f32 x)
{
    const f32 eps = 1e-7f;
    if (x < eps) x = eps;
    else if (x > 1.0f - eps) x = 1.0f - eps;
    return logf(x);
}


f32 logreg_bce(Matrix y_pred, Matrix y_true)
{
    assert(y_pred.data != NULL && y_true.data != NULL);
    assert(y_pred.cols == y_true.cols && y_pred.rows == y_true.rows);

    sz N = y_pred.rows;

    Matrix t1 = matrix_alloc(y_true.rows, y_true.cols);
    Matrix t2 = matrix_alloc(y_true.rows, y_true.cols);
    Matrix tmp = matrix_alloc(y_true.rows, y_true.cols);


    // term1: y * log(y_pred)
    matrix_map(tmp, y_pred, helper_matrix_log);
    matrix_hadamard(t1, y_true, tmp);

    // term2: (1-y)*log(1-ypred)
    matrix_ones(tmp);
    matrix_sub(t2, tmp, y_true); // 1 - y

    matrix_sub(tmp, tmp, y_pred); // tmp = 1 -ypred
    matrix_map(tmp, tmp, helper_matrix_log);
    matrix_hadamard(t2, t2, tmp);

    // t1+t2
    matrix_add(t1, t1, t2);
    matrix_scale(t1, t1, -1.0f/((f32)N));

    f32 loss = matrix_sum(t1);

    matrix_free(&t1);
    matrix_free(&t2);
    matrix_free(&tmp);
    
    return loss;
}

v logreg_fit(LogisticRegression* model, Matrix X, Matrix y, f32 lr, sz epochs)
{
    assert(model != NULL);
    assert(X.data != NULL && y.data != NULL);
    assert(X.cols == model->sz_feature);
    assert(y.rows == X.rows && y.cols == 1);
    assert(lr > 0.0f); 

    sz N = X.rows;
    sz D = X.cols;

    Matrix Xt = matrix_alloc(X.cols, X.rows);
    Matrix E = matrix_alloc(N, 1);
    Matrix y_pred = matrix_alloc(N, 1);
    Matrix dW = matrix_alloc(D, 1);

    matrix_transpose(Xt, X);


    f32 scaleFactor = 1.0f/((f32)N);


    for(sz i = 0; i < epochs; i++)
    {
        logreg_predict(model, y_pred, X);
        matrix_sub(E, y_pred, y);

        //gradient for dW
        matrix_mul(dW, Xt, E);
        matrix_scale(dW, dW, scaleFactor);

        //gradient for db
        f32 db = scaleFactor * matrix_sum(E);

        matrix_scale(dW, dW, lr);
        matrix_sub(model->W, model->W, dW);

        f32 b_val = matrix_get(model->b, 0, 0);
        matrix_set(model->b, 0, 0, b_val - (db*lr));
    }

    matrix_free(&E);
    matrix_free(&y_pred);
    matrix_free(&dW);
    matrix_free(&Xt);
}