/*
 * File:   main.c
 * Author: Jeehan
 *
 * Created on June 24, 2026, 10:42 PM
 */


#include <xc.h>
#include "clcd.h"

#pragma config WDTE = OFF

static void init_config(void) {
    
    // CLCD initialization
    init_clcd();
    
}

void main(void) {

    init_config();
    
    unsigned char temp;
    unsigned char message[] = "Hello World!____";

    while (1) {

        for(unsigned int i = 0; i < 16; i++){ // i < 16 = 1 IC
            
            
            __delay_ms(496);
            
            clcd_print(message, LINE1(0));
            
            // Move the first char to last
            temp = message[0]; // ~1 IC
            
            for(unsigned int j = 0; j < 15; j++){
                message[j] = message[j + 1]; 
            } // ~15IC
            
            message[15] = temp; // ~1 IC
            
            /*
             *   1 + 15 + 1 + 1 = 18 IC
             *    = 18 Ticks * 200ns
             *    = 3600 ns
             * 
             * Since the required frequency is 500 ms, 500ms - 3.6
             * = 496.4 ms approximated to 496
             */
            
        }

    }

    return;
}
