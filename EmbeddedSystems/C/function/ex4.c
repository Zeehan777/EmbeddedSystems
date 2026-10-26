#include<stdio.h>

int even_odd(int n)
{
    return n % 2;
}

int main()
{
    int num;
    printf("Enter the number : ");
    scanf("%d", &num);  // 8

    if (even_odd(num))
    {
        printf("Number is even\n");
    }
    else
    {
        printf("Number is odd\n");
    }

    return 0;
    
}