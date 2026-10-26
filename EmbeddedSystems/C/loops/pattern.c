#include<stdio.h>

int main()
{
    int rows, columns;
    scanf("%d%d",&rows,&columns);

    for(int i=0; i<rows; i++)//outer loop is running for the roows
    {
        for(int j=0; j<columns; j++)//inner loop is running for columns
        {
            printf("*");
        }
        printf("\n");
    }
}