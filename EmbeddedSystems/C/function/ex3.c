#include<stdio.h>

// double fun(void);

double fun()
{
    return 20.2;
}

int main()
{
    double res;
    res = fun();   // compiler will assume that return type of fun is int

    printf("Res is %g\n", res);
}
