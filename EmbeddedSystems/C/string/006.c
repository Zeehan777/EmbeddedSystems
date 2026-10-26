#include<stdio.h>

int my_strcmp(char *s1, char *s2)
{
    while(*s1 && *s2)
    {
        if ((*s1 != *s2) && (*s1 +32 != *s2) && (*s1 != *s2 + 32))
            return *s1 - *s2;
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

int main()
{
    char str1[50];
    char str2[50];

    printf("Enter the str1 : ");
    scanf("%[^\n]", str1);
    printf("Enter the str2 : ");
    scanf(" %[^\n]", str2);

    int ret = my_strcmp(str1, str2);

    if (ret > 0)
        printf("str1 > str2\n");
    else if (ret < 0)
        printf("str1 < str2\n");
    else
        printf("str1 == str2\n");
    
    return 0;
}