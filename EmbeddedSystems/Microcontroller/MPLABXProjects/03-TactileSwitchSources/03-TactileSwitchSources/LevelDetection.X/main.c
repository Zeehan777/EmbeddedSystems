/*
 * File:   main.c
 */

#include <xc.h>
#include "main.h"

#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT enabled)

static void init_config(void) {
    //PORTD as input
    TRISD = 0x00;
    //led as off
    PORTD = 0x00;
    //RB0 as input
    SW1_DDR = 1; //TRISB = 1
}

void main(void) {
    unsigned long int delay = 50000; 
    init_config();

    while (1) {
        if (SW1 == PRESSED) // RB0 == 0
        {
            //toggle the led
            LED1 = !LED1;
            for(delay = 50000; delay--;);
        }
    }
    return;
}
