#include <stdio.h>
#include "test.h"
#include "models/knn.h"
#include "models/linear_regression.h"
internal test test_knn_classifier(v)
{
    Matrix X_train = matrix_alloc(6, 2);
    Matrix y_train = matrix_alloc(6, 1);


    /* Determistik hesaplama icin iki ayri dense bolge olusturduk */
    f32 x_data[] = {
        0.0f,  0.0f,
        0.0f,  1.0f,
        1.0f,  0.0f,
        10.0f, 10.0f,
        10.0f, 11.0f,
        11.0f, 10.0f
    };
    f32 y_data[] = { 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f };

    for (sz i = 0; i < 12; i++) 
        X_train.data[i] = x_data[i];
    for (sz i = 0; i < 6;  i++) 
        y_train.data[i] = y_data[i];

    KNN clf = knn_create(3, KNN_CLASSIFIER);
    knn_fit(&clf, X_train, y_train);

    matrix_free(&X_train);
    matrix_free(&y_train);

    Matrix X_test = matrix_alloc(2, 2);
    X_test.data[0] = 0.2f;  X_test.data[1] = 0.3f;
    X_test.data[2] = 10.5f; X_test.data[3] = 10.2f;

    Matrix y_true = matrix_alloc(2, 1);
    y_true.data[0] = 0.0f;
    y_true.data[1] = 1.0f;

    Matrix pred = matrix_alloc(2, 1);
    knn_predict(&clf, pred, X_test);

    ASSERT_FLOAT_EQUAL(pred.data[0], 0.0f, 1e-5f);
    ASSERT_FLOAT_EQUAL(pred.data[1], 1.0f, 1e-5f);

    f32 acc = knn_accuracy(pred, y_true);
    ASSERT_FLOAT_EQUAL(acc, 1.0f, 1e-5f);

    /* sisteme hata yapacagi bir aci veriyoruz burada %100 gormeyecegiz*/
    y_true.data[1] = 0.0f;
    f32 w_error = knn_accuracy(pred, y_true);
    ASSERT_FLOAT_EQUAL(w_error, 0.5f, 1e-5f);

    matrix_free(&X_test);
    matrix_free(&y_true);
    matrix_free(&pred);
    knn_free(&clf);

    char msg[128];
    snprintf(msg, sizeof(msg), "test_knn_classifier -> (accuracy: %f, with_error: %f)",
             acc * 100.0f, w_error * 100.0f);
    printSuccess(msg);
}
internal test test_knn_regressor(v)
{
    Matrix X_train = matrix_alloc(4, 1);
    Matrix y_train = matrix_alloc(4, 1);

    /* y=2x olarak yine degerler hesaplama icin dogru girildi */
    X_train.data[0] = 1.0f; 
    y_train.data[0] = 2.0f;
    X_train.data[1] = 2.0f; 
    y_train.data[1] = 4.0f;
    X_train.data[2] = 4.0f; 
    y_train.data[2] = 8.0f;
    X_train.data[3] = 5.0f; 
    y_train.data[3] = 10.0f;

    KNN reg = knn_create(2, KNN_REGRESSOR); /* k = 2*/
    knn_fit(&reg, X_train, y_train);

    /* 2(3)=6 cikmasi gerekiyor zaten en yakinlarindan (4 + 2)/2 den  */
    Matrix X_test = matrix_alloc(1, 1);
    X_test.data[0] = 3.0f;
    Matrix y_true = matrix_alloc(1, 1);
    y_true.data[0] = 6.0f;

    Matrix pred = matrix_alloc(1, 1);
    knn_predict(&reg, pred, X_test);

    ASSERT_FLOAT_EQUAL(pred.data[0], 6.0f, 1e-5f);

    f32 loss = linreg_mse(pred, y_true); /* linear regresyondaki MSE ile test edecegiz contionus number datayi */
    ASSERT_FLOAT_EQUAL(loss, 0.0f, 1e-6f);

    X_test.data[0] = 2.23f;
    y_true.data[0] = 4.46f;
    knn_predict(&reg, pred, X_test);
    f32 loss2 = linreg_mse(pred, y_true);
    f32 expected_pred = 3.0f; // en yakın 2 k: (4.0 + 2) / 2
    f32 expected_loss = (expected_pred - y_true.data[0]) * (expected_pred - y_true.data[0]);
    ASSERT_FLOAT_EQUAL(loss2, expected_loss, 1e-6f);
    

    matrix_free(&X_train);
    matrix_free(&y_train);
    matrix_free(&X_test);
    matrix_free(&y_true);
    matrix_free(&pred);
    knn_free(&reg);

    char msg[128];

    snprintf(msg, sizeof(msg), "test_knn_regressor [test: x = 3] -> (mean_squared_errror: %f)", loss);
    printSuccess(msg);
    snprintf(msg, sizeof(msg), "test_knn_regressor [test: x = 2.23]-> (mean_squared_errror: %f)", loss2);
    printSuccess(msg);


}

int main(v)
{
    test_knn_classifier();
    test_knn_regressor();
    return 0;
}