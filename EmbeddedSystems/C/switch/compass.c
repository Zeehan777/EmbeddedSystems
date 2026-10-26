#include<stdio.h>

int main()
{
    char opt;

    printf("Enter the direction: \n");
    printf("'N' for North\n'E' for East\n'W' for West\n'S' fo South\n");

    scanf("%c",&opt);

    switch (opt)
    {
        case 'N':
        case 'n':
        printf("You are in North Direction\n");
        break;

        case 'E':
        case 'e':
        printf("You are in East Direction\n");
        break;

        case 'W':
        case 'w':
        printf("You are in West Direction\n");
        break;

        case 'S':
        case 's':
        printf("You are in South Direction\n");
        break;
    
        default:
        printf("Invalid direction\n");

    }

    return 0;
}