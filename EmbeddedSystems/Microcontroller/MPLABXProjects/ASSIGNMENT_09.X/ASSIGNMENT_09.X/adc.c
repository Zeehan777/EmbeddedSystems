/*
 * File:   adc.c
 * Author: Jeehan
 *
 * Created on June 8, 2026, 11:28 AM
 */

#include <xc.h>
#include "adc.h"
void adc_init(void) // adc initially
{
    ADCON1 = 0x02;
    ADCON0 = 0x41;
}
unsigned int adc_read(unsigned char channel) // here adc value 
{
    unsigned int value;
    ADCON0bits.CHS = channel;
    for(int i = 0; i < 100; i++)
    {
        ;
    }
    GO_nDONE = 1;
    while(GO_nDONE == 1)
    {
        ;
    }
    value = ADRESH;
    value = value << 2;
    value = value | (ADRESL >> 6);
    return value;
}