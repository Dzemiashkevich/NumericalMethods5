 #include "Methods/Matrix.h"
#include <cmath>
#include <iostream>
#include <__ostream/basic_ostream.h>
#include <fstream>

 int main() {
     double x0=1, xn=10;

     double u_a=1, u_b=0, nu=1;

     int n=100, N=1+n;

     double h=(xn-x0)/(n);

     double ki0=0 , ki1=0 , ki2=0;//ki0=k_{i-0.5},   ki1 = k_{i}, ki2=k_{i+0.5}

     std::fstream File;
     File.open("../Task1.txt", std::ios::out);
     Matrix X(N,1);
     for (int i=0; i<N; i++) {
         X(i,0)=x0+i*h;
     }
     Matrix A(N, N);
     Matrix U (N, 1);
     Matrix F(N,1);

     F(0,0)=u_a;
     F(n,0)=u_b;

     A(0,0)=1;
     A(n, n)=1;

     double qi=0;
     for (int i=1; i<n; i++) {
        ki0=std::pow(X(i,0)+X(i-1,0), 2)/4; //0,929296
        ki2=std::pow(X(i,0)+X(i+1,0),2)/4;//1,288225
        qi=std::pow(X(i,0),2)-std::pow(nu,2);
        A(i, i-1)=ki0/(h*h)+X(i,0)/(2*h);
        A(i, i)=-(ki0+ki2)/(h*h)+qi;
        A(i, i+1)=ki2/(h*h)-X(i,0)/(2*h);
        F(i,0)=0;
    }

     U = Matrix::Result(A, F);
     for (int i=0; i<N; i++) {
         File<<x0+i*h<<"\t"<<U(i,0)<<std::endl;
     }
     system("gnuplot -e \"set terminal png; set output '../Graphics/Graph1_1.png'; plot '../Task1.txt' using 1:2 with linespoints\"");
     File.close();
    return 0;
}
