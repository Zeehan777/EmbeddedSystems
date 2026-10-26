#include<stdio.h>
#include<string.h>

int main()
{
    /*char str[200] = "Hello how are good";

    int len = strlen(str);

    printf("Length is : %d\n", len);

    char *s = strchr(str, 'g');
    printf("%s\n", s);*/

    char str1[100] = "hello";
    char str2[100] = "world";

    strcat(str2, str1);
    printf("%s\n", str1);
    printf("%s\n", str2);

}