#include<stdio.h>

void fun(int n)
{
    if (n == 0)
        return;
    else
    {
        fun(n - 1);
        printf("%d ", n);
    }
    
}

int main()
{
    int num;
    printf("Enter the number : ");
    scanf("%d", &num);
    fun(num);
    printf("\n");

    return 0;
}