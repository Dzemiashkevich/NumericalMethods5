//
// Created by Dzemiashkevich Vlad on 3.10.25.
//
#include <stdexcept>
#ifndef MATRIX_H
#define MATRIX_H

class Matrix {
    int rows, cols;
    double** matrix;

public:
    double val (int i, int j) const;

    void changeval( int i, int j, double val);

    int r() const;

    int c() const;

    Matrix(int rows, int cols);

    Matrix(int rows) : Matrix(rows, rows) {};

    Matrix (const Matrix &A);

    static Matrix T(const Matrix &A);

    static Matrix RandMatrixWithDiagonalDominance(unsigned int rows, unsigned int cols);

    static Matrix RandMatrixWithThreeDiagonal( int rows, int cols);

    static Matrix RandMatrix(unsigned int rows, unsigned int cols);

    static Matrix RandSimmMatrixWithDiagonalDominance(unsigned int rows, unsigned int cols);

    static double norm(const Matrix &A);

    double operator()(int i, int j) const;

    double& operator()(int i, int j);

    Matrix& operator = (const Matrix &Matrix1);

    friend Matrix operator * (const Matrix &Matrix1,const Matrix &Matrix2);

    friend Matrix operator * (const Matrix &Matrix1,const int &C);

    friend Matrix operator * (const Matrix &Matrix1,const double &C);

    friend Matrix operator + (const Matrix &Matrix1,const Matrix &Matrix2);

    friend Matrix operator - (const Matrix &Matrix1,const Matrix &Matrix2);

    static Matrix Result(Matrix A, Matrix F);

    ~Matrix();
};


#endif //MATRIX_H
