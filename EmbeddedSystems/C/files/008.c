#include<stdio.h>

int main()
{
    int num1 = 100;

    FILE *fp = fopen("fwrite.txt", "w+");

    fwrite(&num1, 1, sizeof(num1), fp);
    rewind(fp);

    int num2;

    fread(&num2, 4, 1, fp);
    printf("num2 is %d\n", num2);

    fclose(fp);

    return 0;
}