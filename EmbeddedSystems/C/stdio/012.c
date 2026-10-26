#include<stdio.h>

int main()
{
    int day, month, year;
    printf("Enter your date of birth: \n");
    printf("day/month/year  : ");

    if((scanf("%d/%d/%d", &day, &month, &year) == 3))
    {
        printf("Correct format\n");
    }
    else
        printf("Wrong format\n");
}