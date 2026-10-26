#include<stdio.h>

int modify(int n);   // function declaration

int main()
{
    int num, res;
    printf("Enter the number : ");
    scanf("%d", &num);  // 6

    res = modify(num);    // function call
    printf("Res is %d\n", res);

    return 0;
}

int modify(int n)   // function definition
{
    // statements
    n = n + 2;
    return n;

}