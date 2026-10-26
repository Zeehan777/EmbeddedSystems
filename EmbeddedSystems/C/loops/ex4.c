#include<stdio.h>

int main()
{
    int n;
    printf("Enter the limit : ");
    scanf("%d", &n);

    for( ; n > 0; n--)
    {
        printf("%d ", n);
    }
    printf("\n");

    return 0;
}