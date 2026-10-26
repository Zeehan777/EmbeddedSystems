/*
 * File:   ssd.c
 * Author: zeeha
 *
 * Created on 23 April, 2026, 7:35 PM
 */


#include <xc.h>
#include "ssd.h"

void init_ssd(void) 
{
    /* Setting the SSD data line as Output */
    SSD_DATA_PORT_DDR = 0x00; //PORTD AS OUTPUT
    
    /* Setting SSD Control Line as Output (RA5 - RA2)*/
    SSD_CONTROL_PORT_DDR = SSD_CONTROL_PORT_DDR & 0x03;  //0000 0011
    //TRISA = 0x00; X X X X X X = 0 0 0 0 X X
    SSD_CONTROL_PORT = SSD_CONTROL_PORT & 0x03; // PORTA & 0000 0011
    //0000
}

void display(unsigned char data[]) 
{
    unsigned char digit;
    
    for (digit = 0; digit < MAX_SSD_CNT; digit++) //4 0 to 3
    {
        SSD_DATA_PORT = data[digit];
        SSD_CONTROL_PORT = (SSD_CONTROL_PORT & 0x03) | (0x04 << digit);
        
        for (unsigned long int wait = 400; wait--; );
    }
}
