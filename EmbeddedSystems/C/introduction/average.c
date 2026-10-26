//Date - 12/12/2025 
#include<stdio.h>

int main()
{
    int n1, n2, n3;

    printf("Enter the numbers : ");
    scanf("%d%d%d", &n1, &n2, &n3);

    float avg = (float)(n1 + n2 + n3) / 3;

    printf("Average is %g\n", avg);

    return 0;
}