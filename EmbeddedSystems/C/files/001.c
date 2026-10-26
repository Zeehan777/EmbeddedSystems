#include<stdio.h>

int main()
{
    FILE *fptr = fopen("abcd.txt", "r");

    char ch;

    while((ch = fgetc(fptr)) != -1)
        putchar(ch);

    fclose(fptr);
}