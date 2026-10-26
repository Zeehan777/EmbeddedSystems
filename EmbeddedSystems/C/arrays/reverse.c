#include<stdio.h>

int main()
{
    int size, i;
    printf("Enter size : ");
    scanf("%d", &size);
    int arr[size];
    printf("Enter elements of array : ");
    for (i = 0; i < size; i++)
    {
       scanf("%d", &arr[i]); // 5, 4, 3, 2, 1
    }

    for (i = 0; i < size/2; i++)
    {
        // logic
        int temp = arr[i];
        arr[i] = arr[size - 1 - i];
        arr[size - 1 - i] = temp;
    }

    for (i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");
    
}    