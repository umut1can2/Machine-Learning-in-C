#ifndef KNN_H
#define KNN_H
#include "matrix.h"
#include "generic_types.h"
typedef enum{
    KNN_CLASSIFIER,
    KNN_REGRESSOR
} KNNType;

typedef struct {
    Matrix X;
    Matrix y;
    sz k;
    KNNType type;
} KNN;

KNN knn_create(sz k, KNNType type);
v knn_fit(KNN* knn, Matrix X, Matrix y);
v knn_free(KNN* knn);
v knn_predict(KNN* knn, Matrix out, Matrix X);
f32 knn_accuracy(Matrix y_pred, Matrix y_true);
#endif
