#include<stdio.h>

int main()
{
    char *str = "Hello";

    str[1] = 'i';  // it is illegal

    printf("str : %s\n", str);

    printf("Good Evening\n");
}