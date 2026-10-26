/*
 Name - Jeehan
 Date - 26/06/2026
 Description - A06 - Implement a LED dimmer application
 *                   using PWM (Timer ISR Based)
 * */


#include <xc.h>
#include "main.h"

#pragma config WDTE = OFF

void init_config()
{
    TRISD0 = 0;
    TRISA0 = 1;
    
    LED = 0;
    
    init_adc();
    init_timer0();
}

void main(void)
{
    unsigned int adc_val;
    unsigned char prev_duty = 255;
    
    init_config();
    
    while (1) 
    {
        adc_val = read_adc();
        
        unsigned char new_duty = adc_val / 10;
        
        if(new_duty != prev_duty)
        {
            duty = new_duty;
            prev_duty = new_duty;
        }
    }
}

