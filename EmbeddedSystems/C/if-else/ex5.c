 //Date - 15/12/2025
 //Find the grades of a student
#include <stdio.h>

int main()
{
    int marks;
    printf("Enter marks: ");
    scanf("%d", &marks);

    if(marks < 0 || marks > 100)
    {
        printf("Invalid input\n");
        return 1;
    }

    if (marks >= 90 && marks <= 100)
        printf("Grade A\n");
    else if (marks >= 75 && marks <= 89)
        printf("Grade B\n");
    else if (marks >= 60 && marks <= 74)
        printf("Grade C\n");
    else if (marks >= 45 && marks <= 59)
        printf("Grade D\n");
    else if (marks >= 0 && marks < 44)
        printf("Grade F (Fail)\n");
    else
        printf("Failed\n");

    return 0;
}
