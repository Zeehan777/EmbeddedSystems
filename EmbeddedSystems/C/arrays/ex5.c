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
       scanf("%d", &arr[i]);
    }
    int max = arr[0];
    for (i = 0; i < size; i++)
    {
        if (max < arr[i])
            max = arr[i];
    }

    printf("Largest element is %d\n", max);
}    