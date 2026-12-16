#include "models/knn.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

 typedef struct {
    f32 distance;
    f32 label;
} Neighbour;

KNN knn_create(sz k, KNNType type){
    assert(k > 0);

    return (KNN){
        .k = k,
        .type = type
    };
} 


static int cmp_neig(const void* a, const void* b)
{
    const Neighbour* x = (const Neighbour*)a;
    const Neighbour* y = (const Neighbour*)b;

    if(x->distance > y->distance) return 1;
    if(x->distance < y->distance) return -1;
    else return 0;
}

static f32 majority(const Neighbour* n, sz k){
    f32 best_one = n[0].label;
    sz best_count = 0;

    for(sz i = 0; i < k; i++){
        sz count = 0;

        for(sz j = 0; j< k; j++){
            if(n[j].label == n[i].label){
                count++;
            }
        }

        if(count > best_count){
            best_count = count;
            best_one = n[i].label;
        }
    }

    return best_one;
}

v knn_fit(KNN* knn, Matrix X, Matrix y)
{
    assert(knn != NULL);
    assert(X.data != NULL && y.data != NULL);
    assert(X.rows == y.rows);
    assert(y.cols == 1);

    knn->X = matrix_alloc(X.rows, X.cols);
    knn->y = matrix_alloc(y.rows, y.cols);

    memcpy(knn->X.data, X.data, (sizeof(f32)*X.rows*X.cols));
    memcpy(knn->y.data, y.data, (sizeof(f32)*y.cols*y.rows));

}

v knn_free(KNN* knn){
    assert(knn != NULL);
    matrix_free(&knn->X);
    matrix_free(&knn->y);
    knn->k = 0;
}

v knn_predict(KNN* knn, Matrix out, Matrix X)
{
    assert(knn != NULL);
    assert(knn->X.data != NULL && knn->y.data != NULL);
    assert(out.data != NULL && X.data != NULL);
    assert(out.rows == X.rows);
    assert(out.cols == 1);
    assert(X.cols == knn->X.cols);

    sz N = knn->X.rows;
    sz D = knn->X.cols;
    sz M = X.rows;
    sz k = (knn->k < N) ? knn->k : N;

    Neighbour *n = malloc(N * sizeof(Neighbour));
    
    for(sz i = 0; i < M; i++){
        const f32* test_row = &X.data[i * D];

        /*  finding euclid distance */
        /*  in here distance is sum of the columns difference*/
        for(sz j = 0; j < N; j++){
            const f32* x_row = &knn->X.data[j * D];
            f32 distance_squared = 0.0f;
            for(sz d=0; d < D; d++){
                f32 diff = test_row[d] - x_row[d];
                distance_squared += diff * diff;
            }
            n[j].distance = distance_squared;
            n[j].label = knn->y.data[j];
        }
        /* Sort distance ascending */
        qsort(n, N, sizeof(Neighbour), cmp_neig);

        /* find out what is the type of the job*/
        if(knn->type == KNN_CLASSIFIER){
            out.data[i] = majority(n,k);
        } else{
            f32 sum = 0.0f;
            for(sz j = 0; j < k; j++){
                sum += n[j].label;
            }
            out.data[i] = sum / (f32)k;
        }
    }
    free(n);
}

/* Add score metrics, accuracy */
f32 knn_accuracy(Matrix y_pred, Matrix y_true)
{
    assert(y_pred.data != NULL && y_true.data != NULL);
    assert(y_pred.rows == y_true.rows && y_pred.cols == y_true.cols);
    assert(y_pred.cols == 1);

    sz totalCorrectAnswers = 0;

    sz i = 0;
    for(; i < y_pred.rows; i++)
        if(fabsf(y_pred.data[i] - y_true.data[i]) < 1e-5f)
            totalCorrectAnswers += 1;
    return ((f32)totalCorrectAnswers/(f32)y_pred.rows);
}