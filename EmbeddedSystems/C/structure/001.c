#include<stdio.h>

struct Student
{
    int id;
    char name[20];
    char add[60];
    float marks;
}; // data segment

int main()
{
    // int num = 10;
    struct Student St1 = {101, "Emertxe", "Karnataka", 99.9};  // stack segment

    printf("Size of structure is --> %lu\n", sizeof(St1));
    printf("Id is %hhu\n", &St1.id);
    printf("Name is %hhu\n", St1.name);
    printf("Address is %hhu\n", St1.add);
    printf("Marks is %hhu\n", &St1.marks);

    return 0;

}
