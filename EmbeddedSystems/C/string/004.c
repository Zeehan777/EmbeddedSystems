#include<stdio.h>

void my_strcpy(char *d, char *s)
{
    int i = 0;
    while(s[i])
    {
        d[i] = s[i];
        i++;
    }
    d[i] = '\0';
}

int main()
{
    char src[100], dest[100];

    printf("Enter the string : ");
    scanf("%[^\n]", src);

    my_strcpy(dest, src);

    printf("Destination string is %s\n", dest);
}