#include<stdio.h>

struct Student
{
    int id;
    char name[20];
    char add[60];
    float marks;
};

int main()
{
    struct Student S1, S2, S3;
    
    printf("Enter id for student : ");
    scanf("%d", &S1.id);
    printf("Enter the name : ");
    scanf(" %[^\n]", S1.name);
    printf("Enter the address : ");
    scanf(" %[^\n]", S1.add);
    printf("Enter the marks : ");
    scanf("%f", &S1.marks);

    printf("Enter id for student : ");
    scanf("%d", &S2.id);
    printf("Enter the name : ");
    scanf(" %[^\n]", S2.name);
    printf("Enter the address : ");
    scanf(" %[^\n]", S2.add);
    printf("Enter the marks : ");
    scanf("%f", &S2.marks);

    printf("Enter id for student : ");
    scanf("%d", &S3.id);
    printf("Enter the name : ");
    scanf(" %[^\n]", S3.name);
    printf("Enter the address : ");
    scanf(" %[^\n]", S3.add);
    printf("Enter the marks : ");
    scanf("%f", &S3.marks);

    //printf("Id     Name     Marks     Address\n");
    printf("%d%25s   %g%35s\n", S1.id, S1.name, S1.marks, S1.add);
    printf("%d%25s   %g%35s\n", S2.id, S2.name, S2.marks, S2.add);
    printf("%d%25s   %g%35s\n", S3.id, S3.name, S3.marks, S3.add); 
}