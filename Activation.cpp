#include "Activation.h"
#include <cmath>
// apply Relu to the whole matrix
Matrix activation::relu(const Matrix& m) {
    Matrix mat(m);
    for (int i = 0; i < mat.get_cols()*mat.get_rows(); i++) {
        if (mat[i] < 0) {
            mat[i] = 0;
        }
    }
    return mat;
}
// apply foftmax to the whole matrix
Matrix activation::softmax(const Matrix& m) {
    Matrix mat(m);
    float exp_sum = 0;
    for (int i = 0; i < mat.get_cols()*mat.get_rows(); i++) {
        exp_sum += std::exp(mat[i]);
    }
    for (int i = 0; i < mat.get_cols()*mat.get_rows(); i++) {
        mat[i] = std::exp(mat[i])/exp_sum;
    }
    return mat;
}