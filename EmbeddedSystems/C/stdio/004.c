#include<stdio.h>

int main()
{
    char ch;
    for(; (ch = getchar()) != -1; )
    {
        putchar(ch);
    }
    printf("End of file\n");
}