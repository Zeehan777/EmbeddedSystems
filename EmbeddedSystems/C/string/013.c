#include<stdio.h>
#include<string.h>
#include<unistd.h>

void rotate(char *str)
{
    int len = strlen(str); // 5
    char temp = str[0];
    int i = 1;
    while(str[i])
    {
        str[i - 1] = str[i];
        i++;
    }
    str[i - 1] = temp;
    usleep(90000);
    printf("%s\r", str);
    fflush(stdout);
}

int main()
{
    char str[100];
    printf("Enter the string : ");
    scanf("%[^\n]", str);  // Hello
    char ch[] = "                   ";

    strcat(str, ch);

    while(1)
        rotate(str);
}