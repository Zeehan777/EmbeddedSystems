#include<stdio.h>

int main()
{
    char ch1, ch2, ch3;

    ch1 = getc(stdin);
    ch2 = getc(stdin);
    ch3 = getc(stdin);

    putc(ch1, stdout);
    putc(ch2, stdout);
    putc(ch3, stdout);
}