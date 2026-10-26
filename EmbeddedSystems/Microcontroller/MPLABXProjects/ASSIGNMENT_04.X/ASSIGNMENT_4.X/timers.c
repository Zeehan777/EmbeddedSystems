#include"timers.h"
#include<xc.h>
void init_timer1(void)
{
    TMR0IE=1;
    PEIE=1;        
}
