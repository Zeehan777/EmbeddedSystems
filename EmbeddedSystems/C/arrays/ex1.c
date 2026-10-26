#include<stdio.h>

int main()
{
    // datatype array_name[size;]

    int arr[5] = {10, 20, 30, 40, 50};  // declaration of array and also initialisation

    printf("size of array is --> %lu\n", sizeof(arr));

    for(int i = 0; i < 5; i++)
    {
        printf("arr[%d] --> %d\n", i, arr[i]);
    }

    printf("arr is %p\n", arr);
    for(int i = 0; i < 5; i++)
    {
        printf("&arr[%d] --> %p\n", i, &arr[i]);
    }

    return 0;
}