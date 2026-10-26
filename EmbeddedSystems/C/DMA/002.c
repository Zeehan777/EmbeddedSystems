#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main()
{
    char *ptr;
    ptr = malloc(10);
    scanf("%[^\n]", ptr);  // Hii hello

    ptr = realloc(ptr, strlen(ptr));

    puts(ptr);
}