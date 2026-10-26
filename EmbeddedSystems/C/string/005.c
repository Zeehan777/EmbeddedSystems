#include<stdio.h>

int my_strlen(char *str)
{
    int l = 0;
    while(str[l])
        l++;

    return l;
}

void reverse(char *s, int i, int l)
{
    if(i > l)
        return;
    else
    {
        reverse(s, i + 1, l - 1);
        char temp = s[i];
        s[i] = s[l];
        s[l] = temp;
    }
}

int main()
{
    char str[100];

    printf("Enter the string : ");
    scanf("%[^\n]", str); // hello\0

    int len = my_strlen(str);

    reverse(str, 0, len - 1);

    printf("Reversed string is : %s\n", str);

}