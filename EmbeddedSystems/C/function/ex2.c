#include<stdio.h>

void addition(int, int);

int main()
{
    addition(4, 7);  // calling
    addition(2, 5);
    addition(-7, 0);
    addition(3, -8);

    return 0;
}

void addition(int n1, int n2)  // parameter variables
{
    printf("Addition is %d\n", n1 + n2);
    return ;
}