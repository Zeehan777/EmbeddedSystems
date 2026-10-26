#include<stdio.h>

int main()
{
    int num;
    printf("Enter the number : ");
    scanf("%d", &num);

    if (num > 0)
    {
        if(num % 2)
        {
            printf("Positive and odd\n");
        }
        else
        {
            printf("Positive and even\n");
        } 
    }
    else if(num < 0)
    {
        if(num % 2)
        {
            printf("Negative and odd\n");
        }
        else
        {
            printf("Negative and even\n");
        } 
    }
    else
    {
        printf("Num is zero\n");
    }

    return 0;
}