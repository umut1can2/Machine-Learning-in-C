#ifndef __LOGISTIC_REGRESSION__
#define __LOGISTIC_REGRESSION__
#include "matrix.h"
#include "generic_types.h"
typedef struct 
{
    Matrix W;
    Matrix b;
    sz sz_feature;
} LogisticRegression;
LogisticRegression logreg_create(sz feature_count);
v logreg_free(LogisticRegression *logreg);
v logreg_predict(const LogisticRegression *model, Matrix out, Matrix X);
f32 logreg_bce(Matrix y_pred, Matrix y_true);
v logreg_fit(LogisticRegression* model, Matrix X, Matrix y, f32 lr, sz epochs);

#endif