#include<stdio.h>

int main()
{
    FILE *fp = fopen("fprintf.txt", "w+");

    fprintf(fp, "%c %d %lf %s\n", 'A', 1234, 12.3456, "Hello");

    char ch;
    int num;
    double dnum;
    char str[20];

    rewind(fp);

    fscanf(fp, "%c %d %lf %s", &ch, &num, &dnum, str);
    printf("ch is --> %c\nnum is --> %d\ndnum is --> %g\nstr is %s\n", ch, num, dnum, str);

    fclose(fp);
}