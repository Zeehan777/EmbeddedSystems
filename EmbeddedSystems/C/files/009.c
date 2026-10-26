#include<stdio.h>

int main()
{
    FILE *fp;
    fp = fopen("abcd.txt", "r"); // 
    if(fp == NULL)
    {
        perror("");
        return 1;
    }

    printf("Position 1 is %lu\n", ftell(fp));

    fseek(fp, 5, SEEK_SET);

    printf("Position 2 is %lu\n", ftell(fp));

    fseek(fp, -3, SEEK_CUR);

    printf("Position 3 is %lu\n", ftell(fp));

    fseek(fp, -6, SEEK_END);

    printf("Position 4 is %lu\n", ftell(fp));

    fclose(fp);
}