#include<stdio.h>

int fun(int n)
{
    if (n <= 1)
        return 1;
    else
        return fun(n -1) + fun(n - 2);
    
}

int main()
{
    int res = fun(4);

    printf("Res is %d\n", res);
}