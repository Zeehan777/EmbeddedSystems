#include<stdio.h>

int main()
{
    FILE *fp1 = fopen("source.txt", "r");
    FILE *fp2 = fopen("dest.txt", "w");

    if(fp1 == NULL)
    {
        perror("");
        return 1;
    }

    char ch;
    while((ch = fgetc(fp1)) != EOF)
        putc(ch, fp2);

    fclose(fp1);
    fclose(fp2);
}