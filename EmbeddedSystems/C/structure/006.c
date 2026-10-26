#include<stdio.h>

struct dob
{
    int date;
    int month;
    int year;
};  

struct Person
{
    int id;
    char name[20];
    struct dob DOB;
};

int main()
{
    printf("Size of structure is --> %lu\n", sizeof(struct Person));
    struct Person P;

    P.DOB.date = 20;
    printf("Date -> %d\n", P.DOB.date);
}