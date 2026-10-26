#include <stdio.h>

int my_strlen(char *s);

int main()
{
    char str[100];

    printf("Enter the string : ");
    scanf("%[^\n]", str);   // reads string with spaces

    int len = my_strlen(str);

    printf("Length of string is %d\n", len);

    return 0;
}

int my_strlen(char *s)
{
    int l = 0;
    while(s[l] != '\0')
    {
        l++;
    }
    return l;
}
