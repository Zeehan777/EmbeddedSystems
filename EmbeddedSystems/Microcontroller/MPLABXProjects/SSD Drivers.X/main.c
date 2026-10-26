/*
 * File:   main.c
 * Author: zeeha
 *
 * Created on 23 April, 2026, 7:35 PM
 */


#include <xc.h>
#include "ssd.h"

#pragma config WDTE = OFF      // Watchdog Timer Enagle bit (WDT disabled)

static void init_config(void) {
    init_ssd();
}

void main(void) {
    unsigned char ssd[MAX_SSD_CNT];
    
    init_config();
    
    while (1) 
    {
        // To display 1 on ssd
        
        ssd[0] = FIVE;
        ssd[1] = SIX | DOT;
        ssd[2] = SEVEN;
        ssd[3] = EIGHT;
        display(ssd);
    }
    return;
}
