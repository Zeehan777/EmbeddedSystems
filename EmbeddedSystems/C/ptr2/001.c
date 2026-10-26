#include<stdio.h>

int main()
{
    void *ptr;   // generic ptr
    int n = 12;
    ptr = &n;
    printf("%d\n", *(int *)ptr);

    char ch = 'A';
    ptr = &ch;
    printf("%c\n", *(char *)ptr);

    float fnum = 12.5;
    ptr = &fnum;
    printf("%f\n", *(float *)ptr);

    double dnum = 123.4567;
    ptr = &dnum;
    printf("%lf\n", *(double *)ptr);
    
}