#include <stdio.h>

int main()
{
    int a, b, result = 0;

    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);

    for (int i = 0; i < b; i++)
        result += a;

    printf("Multiplication = %d\n", result);

    return 0;
}


#include <stdio.h>

int main()
{
    int i;

    for (i = 0; i < 4; i++)
        printf("#");

    for (i = 0; i < 3; i++)
        printf("*");

    for (i = 0; i < 4; i++)
        printf("#");

    return 0;
}


#include <stdio.h>

int main()
{
    int n, i;
    int value = 1;

    printf("Enter the number of terms: ");
    scanf("%d", &n);

    for (i = 1; i <= n; i++)
    {
        value *= 2;
        printf("%d ", value);
    }

    return 0;
}
