#include<stdio.h>

int prime(int n)
{
    for (int i = 2; i*i <= n; i++)
    {
        if (n % i == 0)
        {
            return 0;
        }
    }
    return 1;
}

int main()
{
    int num ;
    printf("Enter the number : ");
    scanf("%d", &num);

    if (prime(num))
        printf("Prime number\n");
    else
        printf("Not a prime number\n");
}