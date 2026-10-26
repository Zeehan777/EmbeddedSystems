#include<stdio.h>

int main()
{
    char str[100];

    sprintf(str, "Hello %d %c %lf", 123, 'D', 67.543);

    puts(str);
}