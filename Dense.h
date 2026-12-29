// Dense.h
#ifndef DENSE_H
#define DENSE_H

#include "Activation.h"
#include "Matrix.h"


typedef Matrix (*ActFunc) (const Matrix&);

// Insert Dense class here...
class Dense {
    Matrix _weights;
    Matrix _biases;
    ActFunc _act_func;

    public:
    Dense(const Matrix& weights, const Matrix& biases, ActFunc act_func);
    Dense();
    Matrix operator()(const Matrix& m) const;
    const Matrix& get_weights() const;
    const Matrix& get_bias() const;
    ActFunc get_activation() const;
};

#endif //DENSE_H
