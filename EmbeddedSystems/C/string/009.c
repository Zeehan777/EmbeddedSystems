#include<stdio.h>

void my_strcat(char *s1, char *s2)
{
    while(*s1 != '\0')
        s1++;

    while(*s2 != '\0')
    {
        *s1 = *s2;
        s1++;
        s2++;
    }
    *s1 ='\0';
}

int main()
{
    char str1[50];
    char str2[50];

    printf("Enter str1 : ");
    scanf()
}