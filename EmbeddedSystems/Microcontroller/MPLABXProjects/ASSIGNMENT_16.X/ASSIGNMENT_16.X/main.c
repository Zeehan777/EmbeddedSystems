/*
 * File:   main.c
 * Author: Jeehan
 * Assignment 16: 1. In this Project a serial communication system is created where the data received from HOST PC
 *                is received by UART and then sent to display on CLCD
 *                2. CLCD scroll option is also present, where if LINE2 and LINE1 get fulled, then LINE2 js 
 *                   moved to LINE1 and new characters are placed on LINE 2.
 * Created on 6 May, 2026, 12:08 PM
 */


// CONFIG
#pragma config WDTE  = OFF

#include <xc.h>
#include <string.h>
#include <stdint.h>
#include "clcd.h"       //  _XTAL_FREQ 20MHz defined here
#include "uart.h"      


volatile uint8_t refresh_flag;


/* Two display buffers */
char str1[LINE_LEN + 1];
 char str2[LINE_LEN + 1];
/*stores Current position across the virtual 32-char window */
 uint8_t pos;     /* 0-15 -> Line1 | 16-31 -> Line2 */

 
 
//fills the buffers with empty spaces so that clcd display does not diplay anything on power-on or reset
static void buf_init(void)
{
    uint8_t i;
    for (i = 0; i < LINE_LEN; i++) { str1[i] = ' '; str2[i] = ' '; }
    str1[LINE_LEN] = '\0';
    str2[LINE_LEN] = '\0';
    pos = 0; 
}


void main(void)
{
    TRISB0=0;  
    init_uart(9600);
    init_clcd();
    buf_init();
    clcd_print("hello",LINE1(0));
    while(1)
    {
        if(refresh_flag)
        {
            refresh_flag=0;
            clcd_print(str1, LINE1(0));
            clcd_print(str2, LINE2(0));
        }
    }

}
