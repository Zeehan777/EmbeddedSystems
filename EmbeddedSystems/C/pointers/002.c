#include<stdio.h>

int main()
{
    int num = 5;
    char ch = 'A';

    int *ptr = &num;
    char *cptr = &ch;

    printf("Address of num is %p\nptr is %p\n", &num, ptr);
    printf("Address of ch is %p\ncptr is %p\n", &ch, cptr);
}