#ifndef __LINEAR_REGRESSION__
#define __LINEAR_REGRESSION__
#include "generic_types.h"
#include "matrix.h"
/*
    LinearRegressin with BatchGradientDescent
*/
typedef struct {
    Matrix W; // agirliklar
    Matrix b; //bias
    sz sz_feature; // feature size
} LinearRegression;

LinearRegression linreg_create(sz feature_size);
v linreg_free(LinearRegression* model);
v linreg_predict(const LinearRegression* model, Matrix out, Matrix X);
f32 linreg_mse(Matrix y_pred, Matrix y_true);
v linreg_fit(LinearRegression* model, Matrix X, Matrix y, f32 lr, sz epochs);

#endif