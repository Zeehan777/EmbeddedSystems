#include<stdio.h>

int main()
{
    int num = 0x100;
    printf("as character -->%c\n", num);
    printf("as decimal -->%d\n", num);
    printf("as octal -->%#o\n", num);
    printf("as hexadecimal -->%#x\n", num);

    return 0;
}