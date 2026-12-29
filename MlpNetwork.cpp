#include "MlpNetwork.h"

// constructar given weights array, bias array and activation function array
MlpNetwork::MlpNetwork(const Matrix weights[], const Matrix biases[], const ActFunc acts[]){
    for (int i=0; i<MLP_SIZE; i++) {
        _layer_lst[i]= Dense(weights[i], biases[i], acts[i]);
    }
}
// apply the whole FFN to a matrix and return the result with the probability
digit MlpNetwork:: operator()(const Matrix& input) const {
    Matrix out(input);
    for (int i=0; i<MLP_SIZE; i++) {
        out = _layer_lst[i](out);
    }
    int max_index = out.argmax();
    digit output;
    output.value = static_cast<unsigned int>(max_index);
    output.probability = out[max_index];
    return output;
}