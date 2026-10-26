//Date - 12/12/2025 
#include<stdio.h>

int main()
{
    char ch;
    int num;
    float temp;
    double lat;

    printf("Enter the character : ");
    scanf("%c", &ch);
    printf("Enter the number : ");
    scanf("%d", &num);
    printf("Enter the temperature : ");
    scanf("%f", &temp); 
    printf("Enter the latitude : ");
    scanf("%lf", &lat);

    printf("%c\n%d\n%f\n%lf\n", ch, num, temp, lat);

    return 0;
}