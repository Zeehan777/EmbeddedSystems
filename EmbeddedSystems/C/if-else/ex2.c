//Date - 15/12/2025
//Number is positive or Negative
#include<stdio.h>

int main()
{
    int num;
    printf("Enter the number : ");
    scanf("%d", &num);

    if (num > 0)
    {
        printf("Positive\n");
    }
    else if(num < 0)
    {
        printf("Negative\n");
    }
    else
    {
        printf("Zero\n");
    }

    return 0;

}