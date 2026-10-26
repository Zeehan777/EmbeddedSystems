#include<stdio.h>

void input(int *ptr, int size)
{
        printf("Enter the elements of array : ");
        for(int i = 0; i < size; i++)
        {
                scanf("%d", (ptr + i));
        }
}

void display(int *ptr, int size)
{
        printf("You have entered : ");
        for(int i = 0; i < size; i++)
        {
                printf("%d ", ptr[i]*ptr[i]);
        }
        printf("\n");
}

int main()
{
    int size;
    printf("Enter the size of array : ");
    scanf("%d", &size);

    int arr[size];

    input(arr,size);

    display(arr, size);

    return 0;
}