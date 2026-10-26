#include<stdio.h>

void modify(int *ptr)
{
    *ptr = 20;
    printf("num from modify function is %d\n", *ptr);
}

int main()
{
    int num = 5;

    modify(&num); // pass by reference

    printf("num from main function is %d\n", num);
    return 0;
}