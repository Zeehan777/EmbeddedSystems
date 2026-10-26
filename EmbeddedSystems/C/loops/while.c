#include<stdio.h>

int main()
{
    int i = 1;
    int count = 0;
    while (i <= 100)
    {
        //to check the i is prime or not
        int j = 2;
        int flag = 0;
        while (j < 1) //to check the number is prime or not
        {
            if (i % j == 0) // if the i value is divisible by no. between 2 and n - 1 its not a prime no.
            {
                flag = 1;
                break;
            }
            j++;
        }    
        if (flag == 0)
        {
            printf("%d",i);
            count++;
        }
        if (count == 5)
        {
            printf("%d",i); //5th prime number
            return 0;
        }
        printf("%d",i);
        i++;
        
    }
    
}