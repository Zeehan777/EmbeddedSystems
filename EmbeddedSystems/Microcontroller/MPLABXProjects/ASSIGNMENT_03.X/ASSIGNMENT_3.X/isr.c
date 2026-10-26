#include <xc.h>
extern unsigned char delay_TMR0;
extern unsigned char delay_TMR1;
extern unsigned char delay_TMR2;
void __interrupt() isr(void)
{
    static unsigned char count0;//holds the no of overflows of TMR0
    static unsigned char count1;//holds the no of overflows of TMR1
    static unsigned int count2;//holds the no of overflows of TMR2
    
    //counting the overflows of TMR0 and setting the delay flag when count==78
    if(TMR0IF)
    {
        TMR0IF=0;
        TMR0=TMR0+6;
        if(count0++==39)
        {
            delay_TMR0=1;
            count0=0;
        }
    }
    
    //counting the overflows of TMR1 and setting the delay flag when count==50
    if(TMR1IF)
   {
        TMR1IF=0;
        TMR1=TMR1+15536;
        if(count1++==50)
        {
            delay_TMR1=1;
            count1=0;
        }
    }
   
   
     //counting the overflows of TMR2 and setting the delay flag when count==78  
    if(TMR2IF)
    {
        TMR2IF=0;
        TMR2=TMR2+6;
        if(count2++==625)
        {
            delay_TMR2=1;
            count2=0;
        }
    }
}