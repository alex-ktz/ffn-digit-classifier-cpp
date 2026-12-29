#include "Dense.h"

// default constructor
Dense::Dense() : _act_func(nullptr) {
}
// constructor given the weight matrix the bias matrix and the activation func
Dense::Dense(const Matrix& weights, const Matrix& biases, ActFunc act_func) :
_weights(weights), _biases(biases), _act_func(act_func) {
}
//return a new matrix that got the layer applied to her
Matrix Dense:: operator()(const Matrix& m) const{
    return _act_func((_weights*m)+_biases) ;
}
const Matrix& Dense:: get_weights() const {
    return _weights;
}

const Matrix& Dense:: get_bias() const {
    return _biases;
}

ActFunc Dense:: get_activation() const {
    return _act_func;
}

