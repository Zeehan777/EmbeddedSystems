#include<stdio.h>

int main()
{
    int size, i; // Garbage value
    
    printf("Enter the size of array : ");
    scanf("%d", &size); //5

    int arr[size]; // declare with size 5

    printf("Enter array elements : ");
    for (i = 0; i < size; i++)
    {
        scanf("%d", &arr[i]);
    }
    printf("Output is : ");
    for (i = 0; i < size; i++)
    {
        printf("%d", arr[i]);
    }

    printf("\n");
    return 0;
    
    
}