#include<stdio.h>

int main()
{
    FILE *fp1 = fopen("photo.jpg", "r");
    FILE *fp2 = fopen("Jeehan.jpg", "w");

    fseek(fp1, 0, SEEK_END);
    unsigned long int size = ftell(fp1);

    //printf("Size is %lu\n", size);

    char buffer[size];

    fseek(fp1, 0, SEEK_SET); // == rewind(fp1)

    fread(buffer, 1, sizeof(buffer), fp1);
    fwrite(buffer, 1, sizeof(buffer), fp2);

    fclose(fp1);
    fclose(fp2);
}