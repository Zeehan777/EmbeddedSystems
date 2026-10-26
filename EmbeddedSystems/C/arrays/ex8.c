#include<stdio.h>

int main()
{
    int size, i;
    printf("Enter the size of array : ");
    scanf("%d", &size);

    int arr[size], even_arr[size], odd_arr[size];

    printf("Enter the element of array : ");
    for (i = 0; i < size; i++)
    {
        scanf("%d", &arr[i]);   
    }
    int even = 0, odd = 0;

    for (i = 0; i < size; i++)
    {
        if (arr[i] % 2)
        {
            odd_arr[odd] = arr[i];
            odd++;
        }
        else
        {
        even_arr[even] = arr[i];
        even++;
        } 
    }
    printf("Odd elemnets are : ");
    for (i = 0; i < odd; i++)
    {
        printf("%d ", odd_arr[i]);
    }
    printf("\n");

    printf("Even elements are : ");
    for (i = 0; i < even; i++)
    {
        printf("%d ", even_arr[i]);
    }
    printf("\n");

    return 0;     
}