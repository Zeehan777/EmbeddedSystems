#include<stdio.h>

int main()
{
    int limit;
    printf("Enter the limit : ");
    scanf("%d", &limit);

    if(limit % 2)
        limit--;

    for(; limit >= 0; limit = limit - 2)
    {
        printf("%d ", limit);
    }
    printf("\n");

    return 0;
}