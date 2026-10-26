//Date - 15/12/2025
//18+ can eligible to vote
#include<stdio.h>

int main()
{
    int age;
    printf("Enter the age : ");
    scanf("%d", &age);

    if(age >= 18)
    {
        printf("Yes, eligible\n");
        printf("Now you can vote\n");
    }
    else
    {
        printf("Not, eligible\n");
    }

    return 0;
}