/*
 * File:   ssd.c
 * Author: Dell
 *
 * Created on 7 June, 2026, 11:49 AM
 */


#include <xc.h>
#include "ssd.h"

static unsigned char digit[] =
{
    0x3F, 0x06, 0x5B, 0x4F,
    0x66, 0x6D, 0x7D, 0x07,
    0x7F, 0x6F
};

void init_ssd_control(void)
{
    TRISD = 0x00;
    TRISA = 0x00;

    PORTD = 0x00;
    PORTA = 0x00;
}

void display(unsigned char *ssd)
{
    static unsigned char i = 0;

    PORTD = digit[ssd[i]];

    static unsigned char ssd_ctrl[] =
    {
        0x04,
        0x08,
        0x10,
        0x20
    };

PORTA = ssd_ctrl[i];

    i++;

    if(i == 4)
    {
        i = 0;
    }
}