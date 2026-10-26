#include<stdio.h>

void swap(void *v1, void *v2, int size)
{
    for(int i = 0; i < size; i++)
    {
        char temp = *(char *)v1;
        *(char *)v1 = *(char *)v2;
        *(char *)v2 = temp;
        (char *)v1++;
        (char *)v2++;
    }
    
}

int main()
{
    int n1 = 10, n2 = 20;

    swap(&n1, &n2, sizeof(n1));

    printf("n1 = %d\tn2 = %d\n", n1, n2);

    double d1 = 12.5, d2 = 23.5;

    swap(&d1, &d2, sizeof(double));

    printf("d1 = %g\td2 = %g\n", d1, d2);
}