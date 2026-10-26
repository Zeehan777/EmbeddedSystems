#include <stdio.h>

void input(int *, int);
int prime(int);

int main()
{
    int size;
    printf("Enter the size of array : ");
    scanf("%d", &size);

    int arr[size];

    input(arr, size);

    printf("Prime numbers in the array are:\n");
    for(int i = 0; i < size; i++)
    {
        if(arr[i] > 1 && prime(arr[i]))
            printf("%d ", arr[i]);
    }

    return 0;
}

void input(int *arr, int size)
{
    printf("Enter %d elements:\n", size);
    for(int i = 0; i < size; i++)
    {
        scanf("%d", &arr[i]);
    }
}

int prime(int n)
{
    for(int i = 2; i * i <= n; i++)
    {
        if(n % i == 0)
            return 0;
    }
    return 1;
}
