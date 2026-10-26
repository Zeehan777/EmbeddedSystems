#include <stdio.h>

int main() 
{
    for (int i = 0; i < 4; i++) 
    {
        char ch = 'A' + i;
        for (int j = 0; j < 4; j++) 
        {
            printf("%c", ch);
            ch++;
        }
        printf("\n");
    }
    return 0;
}
