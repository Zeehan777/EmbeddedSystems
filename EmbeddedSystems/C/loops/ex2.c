#include<stdio.h>

int main()
{
    int num1 = 5;
    int res1 = num1++;

    int num2 = 5;
    int res2 = ++num2;

    printf("Res1 = %d\nRes2 = %d\n", res1, res2);

    return 0;
}