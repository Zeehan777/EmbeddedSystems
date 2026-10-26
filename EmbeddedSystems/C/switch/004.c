// 20/12/2025
// Pre-increment, Post-increment
#include<stdio.h>

int main()
{
    int num1 = 10;
    printf("Num1 value is %d\n", num1++); // 10

    printf("Num1 value is %d\n", num1); // 11

    int num2 = 10;

    printf("Num2 value is %d\n", ++num2); // 11

    printf("Num2 value is %d\n", num1); //11

    return 0;

}