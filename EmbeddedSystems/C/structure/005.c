#include<stdio.h>

struct Person
{
    int id;
    char name[20];
    char add[60];
};

void display(struct Person *P, int size)
{
    for(int i = 0; i < size; i++)
    {
        printf("%-5d%-25s%-30s\n", P[i].id, P[i].name, P[i].add);
    }
}

int main()
{
    // int n1, n2, n3, n4;
    // int arr[5]; // size -> 5 * 4 = 20 bytes

    struct Person P[5]; // size of -> 5 * 84 = 420 bytes
    printf("size of -> %lu\n", sizeof(P));

    for(int i = 0; i < 5; i++)
    {
        printf("Enter id : ");
        scanf("%d", &P[i].id);
        printf("Enter name : ");
        scanf(" %[^\n]", P[i].name);
        printf("Enter address : ");
        scanf(" %[^\n]", P[i].add);
    }

    display(P, 5);
}