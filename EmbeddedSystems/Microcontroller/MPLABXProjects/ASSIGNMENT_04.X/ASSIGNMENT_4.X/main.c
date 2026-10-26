/*
 * File:   main.c
 * Author: Jeehan
 * Assignment 4 : ->LED1 glows at a duty cyle of 10%. 
 *                ->But when switch is pressed it will glow at 
 *                  100 percent duty cycle for 5 sec.s and then back to 
 *                  10 percent duty cycle
 * Time period assumed: 100ms 
 * Created on 18 June, 2026, 10:19 AM
 */


#include <xc.h>
#include"leds_driver.h"
#include"timers.h"
#pragma config WDTE = OFF

static void init_config(void) {
    init_timer1();   
   
    //configuring 
    LED1_ARRAY_DDR=0;
    LED1_ARRAY=0;
    LED1_1=1;
 
    //configuring RB0 as Switch 
    TRISB0=1;

    
    //enabling external interrupt for RB0 switch press
    INTE=1;
}

void main(void) {
    init_config();
    GIE=1;
    TMR1ON=1;
    while (1) {
       
    }
    return;
}
