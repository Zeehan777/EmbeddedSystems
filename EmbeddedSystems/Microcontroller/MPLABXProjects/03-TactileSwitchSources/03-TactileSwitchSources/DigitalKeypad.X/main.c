/*
 * File:   main.c
 */

#include <xc.h>
#include "main.h"
#include "digital_keypad.h"

#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT enabled)
//Toggle led when sw3 is pressed -only once
static void init_config(void) {
    //PORTD pins as output
    LED_ARRAY1_DDR = 0x00;
    //PORTD leds as off
    LED_ARRAY1 = 0x00;
    init_digital_keypad();
}

void main(void) {
    unsigned char key;
    unsigned long int delay;
    init_config();

    while (1) {
        key = read_digital_keypad(STATE);
        if(key == SW3)
        {
            LED1 = !LED1;
            for(delay = 50000;delay--;);
        }
    }
    return;
}
