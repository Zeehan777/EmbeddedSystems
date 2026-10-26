#include<stdio.h>

int main()
{
    int num1, num2;
    char op;
    printf("Enter the expression : (operand1 operator operand2)\n");

    scanf("%d%c%d", &num1, &op, &num2);

    if(op == '/' && num2 == 0)
    {
        printf("num2 cannot be zero\n");
        return 1;
    }

    switch (op)
    {
        case '+':
        printf("Addition is %d\n", num1 + num2);
        break;

        case '-':
        printf("Substraction is %d\n", num1 - num2);
        break;

        case '*':
        printf("Multiplication is %d\n", num1 * num2);
        break;

        case '/':
        printf("Division is %d\n", num1 / num2);
        break;
    
        default:
        printf("Invalid operator\n");

        return 0;
    }
}
