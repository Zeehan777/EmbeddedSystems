#include<stdio.h>

int main()
{
    int n;
    int *iptr = &n;
    printf("iptr is %p\n", iptr);
    iptr++;
    printf("iptr is %p\n", iptr);

    char ch;
    char *cptr = &ch;
    printf("cptr is %p\n", cptr);
    cptr++;
    printf("cptr is %p\n", cptr);

    float fnum;
    float *fptr = &fnum;
    printf("fptr is %p\n", fptr);
    fptr++;
    printf("fptr is %p\n", fptr);

    double dnum;
    double *dptr = &dnum;
    printf("dptr is %p\n", dptr);
    dptr++;
    printf("dptr is %p\n", dptr);

    
}