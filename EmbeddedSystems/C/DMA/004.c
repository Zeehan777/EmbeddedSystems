#include<stdio.h>
#include<stdlib.h>
#include<string.h>

char *my_strdup(char *s)
{
    char *ptr = malloc(strlen(s));
    if(ptr == NULL)
    {
        printf("Memory not allocated successfully\n");
        return NULL;
    }

    strcpy(ptr, s);
    return ptr;
}

int main()
{
    char str[200];
    printf("Enter the string : ");
    scanf("%[^\n]", str);

    char *res = my_strdup(str);

    if(res == NULL)
    {
        printf("String did not copied successfully\n");
        return 1;
    }

    printf("Copied string is : %s\n", res);

    free(res);
    
    return 0;
}