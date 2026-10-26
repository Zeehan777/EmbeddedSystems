#include<stdio.h>

int main()
{
    FILE *fp;
    fp = fopen("print.txt", "w");

    char str[] = "Hello World";
    int i = 0;
    while(str[i] != '\0')
    {
        fputc(str[i], fp);
        i++;
    }

    fclose(fp);
}