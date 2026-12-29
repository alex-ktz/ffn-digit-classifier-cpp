# FFN Digit Classifier (C++)

A small feed-forward neural network (FFN) written from scratch in C++, with no external libraries. It runs inference with pre-trained weights and classifies 28×28 grayscale images:

- **Handwritten digits (MNIST):** predicts the digit 0–9.
- **Blood cells (BloodMNIST):** predicts one of 8 blood-cell types, using the same code with different weights.

Everything is built on a hand-written `Matrix` class: dynamic memory with the rule of three, operator overloading, and exceptions for invalid input.

## Network architecture

```
input (784) ─► Dense 128 + ReLU ─► Dense 64 + ReLU ─► Dense 20 + ReLU ─► Dense 10 + Softmax ─► argmax
```

Each layer computes `act(W·x + b)`. The predicted class is the index of the largest softmax output, and its value is reported as the probability.

## Project structure

| File | Contents |
|---|---|
| `Matrix.h/.cpp` | `Matrix` class: arithmetic, indexing, transpose, vectorize, Hadamard product, norm, argmax, sum, reduced row echelon form, binary file input |
| `Activation.h/.cpp` | `activation::relu` and `activation::softmax` |
| `Dense.h/.cpp` | A fully connected layer (weights, bias, activation function) |
| `MlpNetwork.h/.cpp` | The 4-layer network; returns the predicted class and its probability |
| `main.cpp` | Command-line interface: loads the weights, then classifies images |
| `parameters/`, `images/` | Weights and sample images for digits |
| `bio_parameters/`, `bio_images/` | Weights and sample images for blood cells |
| `plot_img.py` | Shows an image file as a picture (needs numpy and matplotlib) |

## Build

Requires g++ with C++20 support.

```bash
make
```

## Run

Digits:
```bash
./mlpnetwork parameters/w1 parameters/w2 parameters/w3 parameters/w4 \
             parameters/b1 parameters/b2 parameters/b3 parameters/b4
```

Blood cells:
```bash
./mlpnetwork bio_parameters/w1 bio_parameters/w2 bio_parameters/w3 bio_parameters/w4 \
             bio_parameters/b1 bio_parameters/b2 bio_parameters/b3 bio_parameters/b4
```

Then enter an image path (for example `images/im7`) when asked. Enter `q` to quit.

### Example output (`images/im7`)

```
Image processed:
                      ********************
                  **************************
                  ****************************
                  ****************************
                    ****            ********
                                  **********
                                **********
                            **************
                  ************************
                **********************
                ************************
                  **********************
                                  ******
                                ********
              **              **********
          ********          ************
          ****************************
          ************************
          **********************
              **********

Mlp result: 3 at probability: 1
```

### Blood-cell classes

| Index | Class |
|---|---|
| 0 | Basophil |
| 1 | Eosinophil |
| 2 | Erythroblast |
| 3 | Immature granulocyte |
| 4 | Lymphocyte |
| 5 | Monocyte |
| 6 | Neutrophil |
| 7 | Platelet |

Indices 8 and 9 are unused, and their output stays close to 0.

## Background

Written as an exercise for the course *C/C++ for Practical Algorithmics* (67315) at the Hebrew University of Jerusalem. The skeleton headers, `main.cpp`, the `Makefile`, the pre-trained weights and the sample images were provided by the course.
