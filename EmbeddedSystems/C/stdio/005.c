#include<stdio.h>
#include<string.h>

int main()
{
    char str1[50];
    char str2[50];

    // fgets(str1, sizeof(str1), stdin); //abcd\n
    // fgets(str2, sizeof(str2), stdin); //xyz\n

    // printf("%s", str1); // at last new line is there
    // printf("%s", str2);

    fgets(str1, sizeof(str1), stdin); // hello
    scanf("%[^\n]", str2); // hello

    int len1 = strlen(str1);
    int len2 = strlen(str2);
    printf("len1 -> %d\nlen2 -> %d\n", len1, len2);
}