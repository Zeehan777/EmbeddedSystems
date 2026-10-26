#include<stdio.h>

struct Person
{
    int id;
    char name[20];
    char add[60];
};

void fun(struct Person *P)
{
    printf("%d  %s   %s\n", (*P).id, (*P).name, (*P).add);
    (*P).id = 202;
    printf("%d  %s   %s\n", (*P).id, (*P).name, (*P).add);
}

int main()
{
    struct Person P1 = {.name = "Emertxe", .id = 101, .add = "Karnataka"};

    fun(&P1);
    printf("%d  %s   %s\n", P1.id, P1.name, P1.add);
}