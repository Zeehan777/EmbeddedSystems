#include<stdio.h>

int main()
{
    FILE *fp = fopen("fscanf.txt", "r");

    if(fp == NULL)
    {
        perror("");
        return 0;
    }

    int age;
    fscanf(fp, "%*s %*s %*s %*s %d", &age);
    printf("Age is --> %d\n", age);

    fclose(fp);
}