#include<stdio.h>

int my_strlen(char *s)
{
    int l = 0;
    while(s[l])
        l++;

    return l;
}

void reverse(char *s, int len)
{
    for (int i = 0; i < len / 2; i++)
    {
        char ch = s[i];
        s[i] = s[len - 1 - i];
        s[len - 1 - i] = ch;
    }
}

int main()
{
    char str[100];

    printf("Enter the string : ");
    scanf("%[^\n]", str);  // hello world'\0'

    int len = my_strlen(str);

    reverse(str, len);

    printf("Reversed string is : %s\n", str);

    return 0;
}