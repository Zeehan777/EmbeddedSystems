#include<stdio.h>

int main()
{
    char ch;
    printf("Enter a character : ");
    scanf("%c", &ch);

    switch(ch)
    {
        case 'A' ... 'Z': //ellipse
        printf("Upper case alphabet\n");
        break;

        case 'a' ... 'z': //ellipse
        printf("Lower case alphabet\n");
        break;

        case '0'...'9': //ellipse
        printf("Digit\n");
        break;

        default:
        printf("Symbol\n");
    }
    return 0;
}