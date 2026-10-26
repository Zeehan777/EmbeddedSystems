#include<stdio.h>

int swap(int n1, int n2)
{
    n1 = n1 + n2;
    n2 = n1 - n2;
    n1 = n1 - n2;
    printf("n1 = %d    n2 = %d\n", n1, n2);
}

int main()
{
    int num1 = 10, num2 = 20;

    printf("Before calling function :\n");
    printf("num1 = %d   num2 = %d\n", num1, num2);

    swap(num1, num2);

    printf("After calling function :\n");
    printf("num1 = %d  num2 = %d\n", num1, num2);
}