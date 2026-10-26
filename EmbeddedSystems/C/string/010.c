#include<stdio.h>
#include<string.h>

int main()
{
    char main_str[100] = "Good Morning";
    char sub_str[20] = "rni";

    char *ret = strstr(main_str, sub_str);

    if(ret == NULL)
        printf("Sub string does not found\n");
    else
        printf("Sub string found : %s\n",ret);
}