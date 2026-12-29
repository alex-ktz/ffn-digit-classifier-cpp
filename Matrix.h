// Matrix.h
#ifndef MATRIX_H
#define MATRIX_H
#include <iostream>


//******** Don't touch the next lines! ********
//you may use the struct for your conviniece, you dont really have to.
typedef struct matrix_dims {
    int rows, cols;
}matrix_dims;
//******** From now-on you can write your code ********

// Insert Matrix class here...
class Matrix {
    int _rows;
    int _cols;
    float* _data;

    void swap_rows(int r1, int r2);
    void scale_row(int r, float factor);
    void add_row_multiple(int target, int source, float factor);

    public:
    Matrix();
    Matrix(int rows, int cols);
    Matrix (const Matrix &other);
    ~Matrix ();
    Matrix& operator= (const Matrix& other);
    Matrix& operator+= (const Matrix& other);
    Matrix operator+ (const Matrix& other) const;
    Matrix operator* (const Matrix& other) const;
    Matrix operator* (float scalar) const;
    float operator () (int i, int j) const;
    float& operator () (int i, int j);
    float operator [] (int i) const;
    float& operator [] (int i);
    void plain_print () const;
    Matrix& transpose ();
    Matrix& vectorize();
    Matrix dot(const Matrix& other) const;
    float norm() const;
    int argmax() const;
    float sum() const;
    Matrix rref() const;
    int get_rows() const;
    int get_cols() const;
};
Matrix operator*(float scalar, const Matrix& m);
std::ostream& operator<<(std::ostream& os, const Matrix& m);
std::istream& operator>>(std::istream& is, Matrix& m);


#endif //MATRIX_H