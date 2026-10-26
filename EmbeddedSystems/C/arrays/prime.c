#include<stdio.h>

int main()
{
    int size, i, j;
    printf("Enter the size of array : ");
    scanf("%d", &size);

    int arr[size];
    printf("Enter the elements of array : ");
    for (i = 0; i < size; i++)
    {
        scanf("%d", &arr[i]);
    }

    // logic or prime number
    // num = x
    for (int j = 0; j < size; j++) // for all elements in array
    {
        if (arr[j] < 2)
        {
            printf("%d is not prime\n", arr[j]);
            continue;
        }
        if (arr[j] % 2 == 0 && arr[j] != 2)
        {
            printf("%d is not prime\n", arr[j]);
            continue;
        }

        int flag = 1;
        for (i = 2; i * i <= arr[j]; i++)
        {
            if (arr[j] % i == 0)
            {
                flag = 0;
             break;
            }
        if (flag)
        {
            printf("%d is prime\n", arr[j]);
        }
        else
        {
            printf("%d is not prime\n", arr[j]);
        }
        }    
    }
}