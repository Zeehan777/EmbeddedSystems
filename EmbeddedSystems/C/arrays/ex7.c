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
       scanf("%d", &arr[i]); // 1, 2, 3, 4
    }

    for (i = 0; i < size; i++)
    {
        arr[i] = arr[i] * arr[i]; // 3 * 3
        printf("%d ", arr[i]); // 9
    }

    printf("\n");
    
}