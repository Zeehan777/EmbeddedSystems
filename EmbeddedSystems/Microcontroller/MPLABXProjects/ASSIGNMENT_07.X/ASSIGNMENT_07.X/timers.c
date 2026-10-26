#include <xc.h>
#include"timers.h"

void init_timer1(void)
{
    T1CKPS1=1;
    T1CKPS0=1;
   TMR1=15536;    
}
