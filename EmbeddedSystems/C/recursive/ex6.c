#include<stdio.h>

int main()
{
    static int num1 = 10;
    int num2 = num1;

    printf("num is %d\nnum2 is %d\n", num1, num2);

    return 0;
}