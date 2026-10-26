#include<stdio.h>
#include<unistd.h>

int main()
{
    for(int i = 1; i <= 100; i++)
    {
        printf("[Loading................%d%%]\r", i);
        usleep(90000);
        fflush(stdout);
    }
    return 0;
}