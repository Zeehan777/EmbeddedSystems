#include<xc.h>
#define SW1 RB0
#include"leds_driver.h"

void __interrupt() isr(void)
{ 
    static signed int prog_cycle;//counts the no of overflows
    static unsigned char flag;//acts as a control  flag to decide duty cycle of LED1_1 
    
    if(INTF)
    {
        INTF=0;
        LED1_1=1;
        prog_cycle=0;
        flag=1;
    }
    
    
    
    
    if(TMR1IF)
    { 
        TMR1IF=0;
        
        TMR1=TMR1+15538;
        if(!flag)//this code block runs LED at 10 percent duty cycle
        {
            if(prog_cycle<1) //1--> equal to 10 milli sec.s
            {
               LED1_1=1;
            }
            else if(prog_cycle<10)
            {
               LED1_1=0;
            }
            else
            {
                prog_cycle=-1;
            }
        }
        else
        {
            if((prog_cycle!=0)&&(prog_cycle%500==0))
            {
                flag=0;
                prog_cycle=0;
            }
                
        }
        
        prog_cycle++;
        
    }
    
}
