#include<stdio.h>

void fun(int *ptr, int size)  // size is 12 bytes
{
    // statements.
   for(int i = 0; i < size; i++)
   {
        printf("%d\n", *ptr + i);  // *(ptr + i), *(i + ptr), ptr[i], i[ptr]
   }
}

int main()
{
    int arr[3] = {1, 2, 3};             

    fun(arr, 3);
}