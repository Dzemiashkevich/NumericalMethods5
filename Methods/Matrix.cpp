//
// Created by Dzemiashkevich Vlad on 3.10.25.
//

#include "Matrix.h"

#include <cmath>
#include <vector>

double Matrix::val ( int rows, int cols) const{
    return matrix[rows][cols];
}

void Matrix::changeval( int rows, int cols, double val) {
    if (rows>this->rows || this->rows-rows<0|| cols>this->cols || this->cols-cols<0) {
        throw std::out_of_range("Matrix index out of range");
    }
    matrix[rows][cols]=val;
}
int Matrix::r() const{
    return rows;
};
int Matrix::c() const{
    return cols;
};
    Matrix::Matrix( int rows, int cols) {
        this->rows = rows;
        this->cols = cols;
        matrix = new double*[rows];
        for (int i = 0; i < rows; i++) {
            matrix[i] = new double[cols]();
        }
    }

    Matrix::Matrix(const Matrix& A) {
        this->rows = A.rows;
        this->cols = A.cols;
        matrix = new double*[rows];
        for (int i = 0; i < rows; i++) {
            matrix[i] = new double[cols]();
        }
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                matrix[i][j] = A.matrix[i][j];
            }
        }
    }

    Matrix::~Matrix() {
        for (int i = 0; i < rows; i++) {
            delete[] matrix[i];
        }
        delete[] matrix;
    }

Matrix Matrix::RandMatrixWithThreeDiagonal( int rows, int cols) {
        Matrix A(rows,cols);
        A(0,1)=rand()%1000;
        A(0,0)=A(0,1)+rand()%1000+20;
        for (int i = 1; i < rows-1; ++i) {
            A(i,i-1) = rand()%1000;
            A(i,i+1) = rand()%1000;
            A(i,i) =A(i,i+1)+A(i,i-1)+rand()%1000+20 ;
        }
        A(rows-1,rows-2)=rand()%1000;
        A(rows-1,rows-1)=A(rows-1,rows-2)+rand()%1000+20;
        return A;
    }

    Matrix Matrix::T(const Matrix& A) {
        Matrix B(A.cols ,A.rows );
        for (int i=0; i<A.c(); i++) {
            for (int j=0; j<A.r(); j++) {
                B.matrix[i][j]=A.matrix[j][i];
            }
        }
        return B;
    }

double& Matrix::operator()(int i, int j) {
        if (i < 0 || i >= rows || j < 0 || j >= cols)
            throw std::out_of_range("Matrix index out of range");
        return matrix[i][j];
    }

double Matrix::operator()(int i, int j) const {
        if (i < 0 || i >= rows || j < 0 || j >= cols)
            throw std::out_of_range("Matrix index out of range");
        return matrix[i][j];
    }

Matrix& Matrix::operator = (const Matrix &Matrix2) {
        if (rows != Matrix2.rows || cols != Matrix2.cols) {
            throw std::out_of_range("Different number of columns and rows");
        }
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                matrix[i][j]=Matrix2.matrix[i][j];
            }
        }
        return *this;
    }


Matrix operator * (const Matrix &A,const int &C) {
        Matrix B(A.rows, A.cols);
        for (int i = 0; i < A.rows; i++) {
            for (int j = 0; j < A.cols; j++) {
                    B.matrix[i][j]=A.matrix[i][j]*C;
            }
        }
        return B;
    }

Matrix operator * (const Matrix &A,const double &C) {
        Matrix B(A.rows, A.cols);
        for (int i = 0; i < A.rows; i++) {
            for (int j = 0; j < A.cols; j++) {
                B.matrix[i][j]=A.matrix[i][j]*C;
            }
        }
        return B;
    }


    Matrix operator * (const Matrix &A,const Matrix &B) {
    if (A.cols != B.rows) {
        throw std::invalid_argument("The number of rows of the first matrix does not match the number of columns of the second matrix!");
    }
    Matrix C(A.rows, B.cols);
    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < B.cols; j++) {
            for (int k = 0; k < A.cols; k++) {
                C.matrix[i][j]+=A.matrix[i][k]*B.matrix[k][j];
            }
        }
    }
    return C;
}
Matrix operator + (const Matrix &A,const Matrix &B) {
        if (A.cols != B.cols) {
            throw std::invalid_argument("The number of columns of the first matrix does not match the number of columns of the second matrix!");
        }
        else if (A.rows != B.rows) {
            throw std::invalid_argument("The number of rows of the first matrix does not match the number of rows of the second matrix!");
        }
    Matrix C(A.rows, B.cols);
    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < B.cols; j++) {
            C.matrix[i][j]=A.matrix[i][j]+B.matrix[i][j];
        }
    }
    return C;
}


Matrix operator - (const Matrix &A,const Matrix &B) {
        if (A.cols != B.cols) {
            throw std::invalid_argument("The number of columns of the first matrix does not match the number of columns of the second matrix!");
        }
        else if (A.rows != B.rows) {
            throw std::invalid_argument("The number of rows of the first matrix does not match the number of rows of the second matrix!");
        }
        Matrix C(A.rows, B.cols);
        for (int i = 0; i < A.rows; i++) {
            for (int j = 0; j < B.cols; j++) {
                C.matrix[i][j]=A.matrix[i][j]-B.matrix[i][j];
            }
        }
        return C;
    }


Matrix Matrix::RandMatrix(unsigned int rows, unsigned int cols) {
        Matrix A(rows, cols);
        for (int i = 0; i < rows ; ++i) {
            for (int j=0; j < cols; ++j) {
                A.matrix[i][j] = rand() % (3000) / 11;
            }
        }
        return A;
    }

Matrix Matrix::RandMatrixWithDiagonalDominance(unsigned int rows, unsigned int cols) {
        if (cols!=rows) {
            throw std::out_of_range("Matrix must be square");
        }
        Matrix A(rows, cols);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; j++) {
                A.matrix[i][j] = 0.;
            }
        }
        double Aii=0;
        for (int i = 0; i < rows ; ++i) {
            for (int j=0; j < cols; ++j) {
                A.matrix[i][j] = rand() % (3000) / 11;
                Aii+= abs(A.matrix[i][j]);
            }
            A.matrix[i][i]=Aii+ (rand() % 1000) / 100.0 + 1.0;
            Aii=0;
        }
        return A;
    }

Matrix Matrix::RandSimmMatrixWithDiagonalDominance(unsigned int rows, unsigned int cols) {
        if (cols!=rows) {
            throw std::out_of_range("Matrix must be square");
        }
        Matrix A(rows, cols);
        Matrix B(rows,cols);
        double Bii=0;
        for (int i = 0; i < rows ; ++i) {
            for (int j=0; j < cols; ++j) {
                B.matrix[i][j] = ((rand() % 1000) / 500.0)-1;
                Bii+= abs(B.matrix[i][j]);
            }
            B.matrix[i][i]=2*Bii/sqrt(Bii)+(rand() % 1000) / 50.0;
            Bii=0;
        }
        A=Matrix::T(B)*B;
        return A;
    }


double Matrix::norm(const Matrix & A) {
        double norm=0;
        for (int i = 0; i < A.rows; i++) {
            for (int j=0; j < A.cols; j++) {
                if (norm < abs(A.matrix[i][j])) {
                    norm = abs(A.matrix[i][j]);
                }
            }
        }
        return norm;
    }

Matrix Matrix::Result(Matrix A, Matrix F) {
        Matrix AnswerX(A.r(),1);
        double alpha = -A(0,1) / A(0,0);
        double beta = F(0,0) / A(0,0); //beta1=Beta[0]
        std::vector<double> Beta, Alpha;
        int rows = A.r();
        Alpha.push_back(alpha);
        Beta.push_back(beta);
        for ( int i = 1; i < rows-1; ++i) {
            beta = (F(i,0) - A(i,i - 1) * beta) / (A(i,i) + A(i,i - 1) * alpha);
            alpha = -(A(i,i+1)) / (A(i,i) + A(i,i - 1) * alpha);
            Alpha.push_back(alpha);
            Beta.push_back(beta);
        }
        Beta.push_back((F(rows-1,0)-A(rows-1,rows-2)*Beta[rows-2])/(A(rows-1,rows-1)+A(rows-1,rows-2)*Alpha[rows-2]));
        AnswerX(rows-1,0) = Beta[rows-1];
        for (int i = rows-2; i >= 0; --i) {
            AnswerX(i,0) = Alpha[i] * AnswerX(i + 1,0) + Beta[i];
        }
        return AnswerX;
    }






