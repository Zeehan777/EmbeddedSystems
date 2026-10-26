#include<stdio.h>
#include<string.h>

struct Student
{
    int id;
    char name[20];
    char add[60];
    float marks;
};

int main()
{
    struct Student St1;

    St1.id = 202;
    // St1.name = "abcd";
    strcpy(St1.name, "abcd");
    printf("%d   %s\n", St1.id, St1.name);
}