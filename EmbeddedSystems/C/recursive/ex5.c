#include<stdio.h>

void fun(int n)
{
    static int i = 0;
    if (n == 1)
        return;
    else
    {
        fun(n-1);
        printf("i is %d\n", i++);
    }
}

int main()
{
    fun(4);

    return 0;
}