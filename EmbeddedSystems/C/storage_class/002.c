#include<stdio.h>
extern int n;

void fun(void)
{
    printf("From fun function -> %d\n", n);
}