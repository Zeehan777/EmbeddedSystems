#include <xc.h>
#include"timers.h"

void init_timer0(void)
{
   PS2=PS1=PS0=1;//configuring PRESCALER with a ratio of 1:256 
   TMR0=6;
   TMR0IE=0;
}
void init_timer1(void)
{
   TMR1=15536;    
   TMR1IE=1;
}

void init_timer2(void)
{
   PS2=PS1=PS0=1;//configuring PRESCALER with a ratio of 1:256
   TMR2=6; 
   TMR2IE=0;
}