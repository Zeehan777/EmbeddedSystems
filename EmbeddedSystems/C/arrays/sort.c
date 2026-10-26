#include<stdio.h>

int main()
{
    int size, i, j;
    printf("Enter the size of array : ");
    scanf("%d", &size);

    int arr[size];
    printf("Elements are :");
    for (i = 0; i < size; i++)
    {
        scanf("%d", &arr[i]);
    }

    for (i = 0; i < size - 1; i++)
    {
        for (j = 0; j < size - 1 - i; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                // swap
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }   
        }
    }
    printf("Sorted array is : ");
    for (i = 0; i < size; i++)
    {
        printf("%d " , arr[i]);
    }
    printf("\n");
    
}