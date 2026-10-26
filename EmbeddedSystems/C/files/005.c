#include<stdio.h>

int main()
{
    FILE *fp = fopen("abcd.txt", "r");
    if(fp == NULL)
    {
        perror("");
        return 1;
    }

    if(ferror(fp))
        printf("Not allowed 1\n");

    fputc('A', fp);  // not allowed
    
    if(ferror(fp))
        printf("Not allowed 2\n");

    clearerr(fp);  // clear all the previous errors 

    if(ferror(fp))
        printf("Not allowed 3\n");

    fclose(fp);
}