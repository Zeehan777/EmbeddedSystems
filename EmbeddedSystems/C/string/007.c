#include<stdio.h>

char *my_strchr(char *s, char ch)
{
    while(*s != '\0')
    {
        if(*s == ch)
            return s;

        s++;
    }
    return NULL;
}

int main()
{
    char str[50];
    printf("Enter the string : ");
    scanf("%[^\n]", str);  // hello\n

    char ch;
    printf("Enter the character : ");
    scanf(" %c", &ch);

    char *ret = my_strchr(str, ch);

    if(ret == NULL)
    {
        printf("Character is not present\n");
    }
    else
        printf("%s\n", ret);
}