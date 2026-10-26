#include <xc.h>
#include"main.h"//contains the flag that gets set when timer counts 1 second

void __interrupt() isr(void)
{
    static int count;
    if(TMR1IF)
    {
        count++;
        TMR1=TMR1+15538;
        if(count==750)
        {
            count=0;
            flag=1;    
        }
        TMR1IF=0;
    }
}