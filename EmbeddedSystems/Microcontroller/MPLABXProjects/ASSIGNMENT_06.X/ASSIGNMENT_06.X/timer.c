#include "main.h"

unsigned char duty = 0;
unsigned char pwm_count = 0;

void init_timer0(void)
{
    OPTION_REG = 0x00;
    TMR0 = 0;
    
    TMR0IE = 1;
    GIE = 1;
}

void __interrupt() isr(void)
{
    if(TMR0IF)
    {
        TMR0IF = 0;
        TMR0 = 200;
        
        pwm_count++;
        if(pwm_count >= 100)
            pwm_count = 0;
        
        if(pwm_count < duty)
            LED = 1;
        else
            LED = 0;
    }
}
