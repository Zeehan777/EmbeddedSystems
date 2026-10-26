/*
 * File:   ssd.c
 * Author: Jeehan
 *
 * Created on May 27, 2026, 12:00 PM
 */


#include <xc.h>
#include "ssd.h"

#pragma config WDTE = OFF




void init_ssd(){

    // Control lines as output (writing to the line)
    SSD_CTRL_DDR = SSD_DDR & 0x03;
    SSD_CTRL = SSD_CTRL & 0x03; // x x 0 0 0 0 1 1
    
    // SSD as output
    SSD_DDR = 0;
    
    // Turn off all the LED's
    SSD = 0x00;
    
}


void display_in_ssd(int data){
    
    int divisors[4] = {1000, 100, 10, 1};
    
    for(unsigned int i = 0; i < 4; i++){
        
        // Select ssd
        SSD_CTRL = ssd_ctrl_values[i];
        SSD = values[(data / divisors[i]) % 10];
        
        for(unsigned long int delay = 400; delay--;);
    }
    
}