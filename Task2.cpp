#include "Methods/Matrix.h"
#include <fstream>
#include <iostream>

int main() {
    int n=100, N=1+n;
    double T_b=420, T_inf=290, hp_kA=22, L=0.1;
    double Bi=hp_kA*L*L;
    double h=1/n;
    Matrix A(N,N);
    Matrix B(N,1);
    Matrix Xi (N,1);
    for (int i=0; i<N; i++) {
        Xi(i,0)=i*h;
    }
    A(0,0)=1;
    A(n,n)=1;
    A(n,n-1)=-1;

    B(0,0)=1;
    for (int i=1; i<n; i++) { // 0 100
        A(i,i-1)=1./(h*h);
        A(i,i)=-2./(h*h)-Bi;
        A(i,i+1)=1./(h*h);
    }
    Matrix Answer=Matrix::Result(A,B);
    Matrix T(N,1);
    Matrix X(N,1);
    for (int i=0; i<N; i++) {
        T(i,0)=Answer(i,0)*(T_b-T_inf)+T_inf;
        X(i,0)=i*h*L;
    }
    std::fstream file;
    file.open("../Task2.txt", std::ios::out);
    for (int i=0; i<N; i++) {
        file<<X(i,0)<<"\t"<<T(i,0)<<std::endl;
    }
    file.close();
    system("gnuplot -e \"set terminal png; set output '../Graphics/Graph2.png'; plot '../Task2.txt' using 1:2 with linespoints\"");
    return 0;
}