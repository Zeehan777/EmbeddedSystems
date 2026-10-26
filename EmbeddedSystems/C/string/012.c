#include<stdio.h>

int main()
{
    char *str1 = "Hello";
    char *str2 = "Hello";

    if(str1 == str2)
    {
        printf("Good\n");
    }
    else
    {
        printf("Bye\n");
    }

    return 0;
}