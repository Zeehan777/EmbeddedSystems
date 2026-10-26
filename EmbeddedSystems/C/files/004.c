#include<stdio.h>

int main()
{
    int count;
    printf("Enter the number of players : ");
    scanf("%d", &count);  // 5

    char name[30];
    FILE *fptr;
    fptr = fopen("Players.txt", "w+");

    while(count--)
    {
        printf("Enter the name : ");
        scanf(" %[^\n]", name);      // Virat

        int i = 0;
        while(name[i])
        {
            fputc(name[i], fptr);
            i++;
        }
        fputc('\n', fptr);
    }

    rewind(fptr);  // used to shift file pointer to initial position (0th position)
    
    char ch;
    printf("Names are : \n");
    while (ch = fgetc(fptr))
    {
        if(feof(fptr))
            break;
        putchar(ch);
    }

    fclose(fptr);
}