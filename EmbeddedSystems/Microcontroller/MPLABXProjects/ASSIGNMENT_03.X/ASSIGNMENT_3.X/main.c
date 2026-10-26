/*
 * File:   main.c
 * Author: Jeehan
 * Assignment 3: To make:
 *                  -> LED 1 should blink when ISR count of TIMER 0  equals .5 sec.s delay
 *                  -> LED 2 should blink when ISR count of TIMER 1 equals .5 sec.s delay
 *                  -> LED 3 should blink when ISR count of TIMER 2 equals .5 sec.s delay
 * Created on 25 June, 2026, 3:07 PM
 */


#include <xc.h>
#include "leds_driver.h"
#pragma config WDTE = OFF

unsigned char delay_TMR0=0;
unsigned char delay_TMR1=0;
unsigned char delay_TMR2=0;


static void init_config(void) {
    
    //configuring LED1_ARRAY as output array
    LED1_ARRAY_DDR=0x00;
    LED1_ARRAY=0x00;
    
    //configuring TMR0 using prescaler ratio of 1:256
    TMR0=6;
    PS2=PS1=PS0=1;
    TMR0IE=1;
   
    //configuring TMR1 with pre scaler ratio of 1:1
    TMR1=15536;
    TMR1IE=1;
    PEIE=1;
    
    
    //configuring TMR2 using prescaler ratio of 1:16
    TMR2=6;
    T2CKPS1=T2CKPS0=1;
    TMR2IE=1;
    PEIE=1;
    
    
}

void main(void) {
    init_config();
    GIE=1;
    //for(unsigned int long i=500;i--;);
    TMR1ON=1;
   // for(unsigned int long i=500;i--;);
    TMR2ON=1;
    while (1) {
    
        //W.R.T TMR0 this LED blinks every .5 secs
        if(delay_TMR0)
        {
            LED1_1=~LED1_1;
            delay_TMR0=0;
        }
        
        //W.r.t TMR1 this LED blinks every .5 secs
        if(delay_TMR1)
        {
            LED1_2=~LED1_2;
            delay_TMR1=0;
        }
        
        //W.r.t TMR2 this LED blinks every .5 secs
        if(delay_TMR2)
        {
            LED1_3=~LED1_3;
            delay_TMR2=0;
        }
    }
    
}
