/*
 * File:   leds_driver.c
 * Author: Jeehan
 *
 * Created on 23 May, 2026, 10:27 AM
 */

#include "leds_driver.h"
#include<xc.h>
void init_LED1_ARRAY() 
{
    //setting led1 array as output
    LED1_ARRAY_DDR=0x00;
    LED1_ARRAY=0X00;
}
void init_LED2_ARRAY() 
{
    //setting led1 array as output
    LED2_ARRAY_DDR=0x00;
}
void init_BOTH_ARRAYS()
{
    LED1_ARRAY_DDR=0X00;
    LED2_ARRAY_DDR=0X00;
}

void PATTERN1()
{
    static unsigned char i=0;
    if(i<8)
    {
        LED1_ARRAY=LED1_ARRAY<<1|0x01;
        i++;
    }
    else if(i<16)
    {
        
        LED1_ARRAY=LED1_ARRAY<<1;
        i++;
    }else if(i<24)
    {
        
        LED1_ARRAY=LED1_ARRAY>>1|0x80;
        i++;
    }else if(i<32)
    {
        LED1_ARRAY=LED1_ARRAY>>1; 
        i++;
    }
    else
    {
        i=0;
    }
}

void PATTERN2()
{
    static unsigned char j=0;
    if(j<8)
    {
        LED1_ARRAY=LED1_ARRAY<<1|0x01;
        j++;
    }
    else if(j<16)
    {
        LED1_ARRAY=LED1_ARRAY<<1;
        j++;
    }
    else
    {
        j=0;
    }
}

void PATTERN3()
{
  LED1_ARRAY=~LED1_ARRAY;    
}

