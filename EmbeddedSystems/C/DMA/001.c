#include<stdio.h>
#include<stdlib.h>

int main()
{
    int *ptr = calloc(5, 4);  // initially it is having garbage value

    if(ptr == NULL)
    {
        printf("Memory is not allocated successfully\n");
    }

    for(int i = 0; i < 5; i++)
    {
        scanf("%d", &ptr[i]);
    }

    for(int i = 0; i < 5; i++)
    {
        printf("%d ", ptr[i]);
    }

    printf("\n");

    free(ptr); // after this ptr will be dangling pointer

    for(int i = 0; i < 5; i++)
    {
        printf("%d ", ptr[i]);
    }

    printf("\n");
    
    return 0;
}
