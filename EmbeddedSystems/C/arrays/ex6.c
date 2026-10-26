#include<stdio.h>

int main()
{
    int size, i;
    printf("Enter size : ");
    scanf("%d", &size);
    int arr[size];
    printf("Enter elements of array : ");
    for (i = 0; i < size; i++)
    {
       scanf("%d", &arr[i]);
    }

    int num;
    printf("Enter what you are searching : ");
    scanf("%d", &num);

    int flag = 0;
    for (i = 0; i < size; i++)
    {
        if (num == arr[i])
        {
            flag = 1;
            break;
        }
    }
    if(flag)
    {
        printf("%d is present\n", num);
    }
    else
    {
        printf("%d is not present\n", num);
    }
    
    return 0;
}    