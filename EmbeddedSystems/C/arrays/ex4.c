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

    for  (i = 0; i < size; i++)
    {
        if(arr[i] % 2)
            printf("%d --> Odd\n", arr[i]);
        else
            printf("%d --> Even\n", arr[i]);    
    }

    return 0;
    
    
}