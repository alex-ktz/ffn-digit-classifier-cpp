#include "Matrix.h"
#include <stdexcept>
#include <utility>
#include <cmath>

#define PRINTING_TRESHOLD 0.1f
#define VEC_COL 1

// default constructor
Matrix::Matrix() : _rows(1), _cols(1), _data(new float[1]()) {
    }
// constructor with rows and cols
Matrix::Matrix(int rows, int cols) : _rows(rows), _cols(cols), _data(nullptr) {
        if (_rows < 1 || _cols < 1) {
            throw std::length_error("Matrix dimensions must be positive");
        }
        _data = new float[rows*cols]();
    }
// constructor from another matrix
Matrix::Matrix (const Matrix& other) : _rows(other._rows), _cols(other._cols),  _data(new float[other._rows * other._cols]) {
        for (int i=0; i<_rows*_cols; i++) {
            _data[i] = other._data[i];
        }
    }
// delete func
Matrix::~Matrix () {
    delete[] _data;
}
//change the existing matrix to the other
Matrix& Matrix:: operator= (const Matrix& other) {
    if (this == &other) {
        return *this;
    }
    float* new_data = new float[other._rows*other._cols];
    for (int i=0; i<other._rows*other._cols; i++) {
       new_data[i] = other._data[i];
    }
    delete[] _data;
    _data = new_data;
    _rows = other._rows;
    _cols = other._cols;
    return *this;
}
//add the matrix to the other
Matrix& Matrix:: operator+= (const Matrix& other) {
    if (_rows != other._rows || _cols != other._cols) {
        throw std::length_error("Matrices dimensions are not matching");
    }
    for (int i=0; i<_rows*_cols; i++) {
        _data[i] += other._data[i];
    }
    return *this;
}
//make a new matrix that is the addition of both (if the size are the same)
Matrix Matrix:: operator+ (const Matrix& other) const{
    Matrix mat(*this);
    mat+=other;
    return mat;
}
//multiply matrices and return a new one
Matrix Matrix:: operator* (const Matrix& other) const {
    if (_cols != other._rows ) {
        throw std::length_error("Matrices dimensions are not matching (a cols should equal b rows)");
    }
    Matrix mat(_rows,other._cols);
    int cells = _rows*other._cols;
    for (int k=0; k<cells; k++) {
        int i = k % other._cols;
        int j =k / other._cols;
        float sum = 0;
        for (int l=0; l<_cols; l++){
            sum+=(_data[j*_cols+l])*other._data[i+other._cols*l];
        }
        mat._data[k]=sum;
    }
    return mat;
}
//multiplication by a scalar
Matrix Matrix:: operator* (float scalar) const{
    Matrix mat(*this);
    for (int i=0; i<_rows*_cols; i++) {
        mat._data[i] *= scalar;
    }
    return mat;
}
//multiplication by scalar from the other side
Matrix operator*(float scalar, const Matrix& m)
{
    return m * scalar;
}
// give a specific index of the data
float Matrix:: operator () (int i, int j) const
{
    if (i < 0 || i >= _rows || j < 0 || j >= _cols)
    {
        throw std::out_of_range("Matrix index out of range");
    }
    return _data[i*_cols+j];
}
//change a specific index in the data
float& Matrix:: operator () (int i, int j)
{
    if (i < 0 || i >= _rows || j < 0 || j >= _cols)
    {
        throw std::out_of_range("Matrix index out of range");
    }
    return _data[i*_cols+j];
}
// give a specific index of the data by absolut value
float Matrix:: operator [] (int i) const
{
    if (i < 0 || i >= _rows*_cols )
    {
        throw std::out_of_range("Matrix index out of range");
    }
    return _data[i];
}
//change a specific index in the data by absolut value
float& Matrix:: operator [] (int i)
{
    if (i < 0 || i >= _rows*_cols)
    {
        throw std::out_of_range("Matrix index out of range");
    }
    return _data[i];
}
// print a matrix through the ostream with ** if above a treshold
std::ostream& operator<<(std::ostream& os, const Matrix& m) {
    for (int i=0; i<m.get_rows()*m.get_cols(); i++) {
        if (i % m.get_cols() == 0 && i > 0) {
            os << std::endl;
        }
        if ( m[i] > PRINTING_TRESHOLD) {
            os <<"**";
        }
        else {
            os <<"  ";
        }
    }
    os << std::endl;
    return os;
}
// recieve a matrix from a binary file
std::istream& operator>>(std::istream& is, Matrix& m)
{
    for (int i = 0; i < m.get_rows() * m.get_cols(); i++)
    {
        is.read(reinterpret_cast<char*>(&m[i]), sizeof(float));
        if (!is)
        {
            throw std::runtime_error("Not enough data in input stream");
        }
    }
    return is;
}

int Matrix:: get_rows() const {
    return _rows;
}

int Matrix:: get_cols() const {
    return _cols;
}
// print a matrix
void Matrix:: plain_print () const{
    for (int i = 0; i < _rows*_cols; i++) {
        if (i % _cols == 0 && i>0) {
            std::cout << std::endl;
        }
        std::cout << _data[i] << " ";
    }
    std::cout << std::endl;
}
// transpose a matrix
Matrix& Matrix::transpose()
{
    float* new_data = new float[_rows * _cols];
    for (int i = 0; i < _rows; i++)
    {
        for (int j = 0; j < _cols; j++)
        {
            new_data[j * _rows + i] = _data[i * _cols + j];
        }
    }
    delete[] _data;
    _data = new_data;
    std::swap(_rows, _cols);
    return *this;
}
// transform the matrix to a 1 col vector
Matrix& Matrix::vectorize()
{
    _rows = _rows*_cols;
    _cols = VEC_COL;
    return *this;
}
//return a new matrix that is the dot product between two matrices
Matrix Matrix::dot(const Matrix& other) const {
    if (_rows != other._rows || _cols != other._cols) {
        throw std::length_error("Matrices dimensions are not matching");
    }
    Matrix mat(_rows, _cols);
    for (int i = 0; i < _rows*_cols; i++){
        mat._data[i] = _data[i]*other._data[i];
    }
    return mat;
}
//divide all the matrix by her norm
float Matrix::norm() const {
    float sum = 0;
    for (int i = 0; i < _rows*_cols; i++) {
        sum += _data[i] * _data[i];
    }
    return std::sqrt(sum);
}
// return the bigger value in the matrix
int Matrix::argmax() const {
    float max = _data[0];
    int max_index = 0;
    for (int i = 1; i < _rows*_cols; i++) {
        if (_data[i] > max){
            max = _data[i];
            max_index = i;
        }
    }
    return max_index;
}
// sum all of the value of the matrix
float Matrix::sum() const {
    float sum = 0;
    for (int i = 0; i < _rows*_cols; i++) {
        sum += _data[i];
    }
    return sum;
}
// helper for the rref that swap two row in the matrix
void Matrix::swap_rows(int r1, int r2)
{
    for (int c = 0; c < _cols; c++)
    {
        std::swap(_data[r1 * _cols + c], _data[r2 * _cols + c]);
    }
}
// helper for the rref that multi^ply a row by a scalar
void Matrix::scale_row(int r, float factor)
{
    for (int c = 0; c < _cols; c++)
    {
        _data[r * _cols + c] *= factor;
    }
}
// helper for rref that add row * scalar to another row
void Matrix::add_row_multiple(int target, int source, float factor)
{
    for (int c = 0; c < _cols; c++)
    {
        _data[target * _cols + c] += factor * _data[source * _cols + c];
    }
}
// return a new matrix so its the full href of the given one
Matrix Matrix::rref() const
{
    Matrix mat(*this);
    int pivot_row = 0;
    for (int c = 0; c < _cols && pivot_row < _rows; c++)
    {
        int found = -1;
        for (int r = pivot_row; r < _rows; r++)
        {
            if (mat(r, c) != 0.0f)
            {
                found = r;
                break;
            }
        }
        if (found == -1)
        {
            continue;
        }
        mat.swap_rows(pivot_row, found);
        float pivot = mat(pivot_row, c);
        mat.scale_row(pivot_row, 1.0f / pivot);
        for (int r = 0; r < _rows; r++)
        {
            if (r != pivot_row)
            {
                float factor = mat(r, c);
                mat.add_row_multiple(r, pivot_row, -factor);
            }
        }
        pivot_row++;
    }
    for (int i = 0; i < _rows * _cols; i++)
    {
        if (mat._data[i] == 0.0f)
        {
            mat._data[i] = 0.0f;   // -0.0f == 0.0f is true, so this turns -0 into 0
        }
    }
    return mat;
}
