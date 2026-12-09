#include "models/linear_regression.h"

LinearRegression linreg_create(sz feature_size)
{
    assert(feature_size > 0);

    LinearRegression model;
    model.sz_feature = feature_size;
    model.W = matrix_alloc(feature_size, 1);
    model.b = matrix_alloc(1, 1);

    matrix_fill_rand(model.W, -0.1f, -.1f);
    matrix_zeros(model.b);

    return model;
}

v linreg_free(LinearRegression* model)
{
    assert(model != NULL);

    matrix_free(&model->W);
    matrix_free(&model->b);
    model->sz_feature = 0;
}

v linreg_predict(const LinearRegression* model, Matrix out, Matrix X)
{
    assert(model != NULL);
    assert(X.data != NULL && out.data != NULL);
    assert(X.cols == model->sz_feature);
    assert(out.rows == X.rows && out.cols == 1); // degisebilir buraya bak sonra

    // X*W + b
    matrix_mul(out, X, model->W); 
    matrix_add_row(out, out, model->b);
}

f32 linreg_mse(Matrix y_pred, Matrix y_true)
{
    assert(y_pred.data != NULL && y_true.data != NULL);
    assert(y_pred.cols == y_true.cols && y_pred.rows == y_true.rows);

    sz N = y_true.rows;
    Matrix diff = matrix_alloc(N, 1);

    matrix_sub(diff, y_pred, y_true); // y_pred - y_true
    matrix_hadamard(diff, diff, diff); // (error)^2
    f32 mse = matrix_sum(diff) / (f32)N; // (error^2)/N

    matrix_free(&diff);
    return mse;
}

v linreg_fit(LinearRegression* model, Matrix X, Matrix y, f32 lr, sz epochs)
{
    assert(model != NULL);
    assert(X.data != NULL && y.data != NULL);
    assert(X.cols == model->sz_feature);
    assert(y.rows == X.rows && y.cols == 1);
    assert(lr > 0.0f); 

    sz N = X.rows;
    sz D = model->sz_feature;
    f32 gradientScale = 2.0f / (f32)N;

    Matrix xT = matrix_alloc(D, N);
    Matrix y_hat = matrix_alloc(N, 1);
    Matrix E = matrix_alloc(N, 1);
    Matrix dW = matrix_alloc(D, 1);

    matrix_transpose(xT, X);

    for(sz epoch = 0; epoch < epochs; epoch++)
    {
        // tum veri seti icin bir tahmin uretir
        linreg_predict(model, y_hat, X);
        matrix_sub(E, y_hat, y); // hata vektoru

        matrix_mul(dW, xT, E); //gradyan hesabi (xT)*E  
        matrix_scale(dW, dW, gradientScale); // 2/N*(xT*E) <-- gradyan
        f32 db = gradientScale * matrix_sum(E);

        // update
        matrix_scale(dW, dW, lr);
        matrix_sub(model->W, model->W, dW);
        model->b.data[0] -= lr * db;
    }

    matrix_free(&xT);
    matrix_free(&dW);
    matrix_free(&y_hat);
    matrix_free(&E);
}