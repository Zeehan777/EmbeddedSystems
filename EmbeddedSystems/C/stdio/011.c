#include<stdio.h>

int main()
{
    char str[] = "My name is Jeehan and my age is 25";

    char name[20];
    int age;

    sscanf(str, "My name is %s and my age is %d", name, &age);

    puts(name);
    printf("name is -> %s\nage is -> %d\n", name, age);
}