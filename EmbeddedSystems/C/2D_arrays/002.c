#include<stdio.h>

int main()
{
    int n;
    printf("Enter rows or cols : ");
    scanf("%d", &n);

    int arr[n][n];
    printf("Enter elements of 2D array : %d x %d : ", n, n);
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }

    printf("X format is : \n");
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            if((i == j) || (i+j == n-1))
                printf("%d ", arr[i][j]);
            else
                printf("  ");
        }
        printf("\n");
    }
}