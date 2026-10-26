#include<stdio.h>

void fun();

int main()
{
    int num;
    printf("Enter num : ");
    scanf("%d", &num);
    printf("From main --> %d\n", num);

    fun();
}