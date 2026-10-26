/*
 * File:   main.c
 * Author: Jeehan
 *  ASSIGNMENT 9
 * Program Description:
 * This project implements a temperature sensor node using an LM35 temperature sensor 
 * and a CLCD display. After power-up or reset, the CLCD displays the project title 
 * on the first line and continuously shows the current room temperature with unit (°C) 
 * on the second line.
 * Created on June 21,, 2026
 */

#include <xc.h>
#include <stdio.h>
#include "lcd.h"
#include "adc.h"
void main()
{
    unsigned int adc_value;
    float  temperature;
    char buffer[16];
    lcd_init();
    adc_init();
    while(1)
    {
        adc_value =  adc_read(0);
        temperature = adc_value;
        temperature =  temperature  *   50;
        temperature = temperature /  1023;
        temperature =  temperature +  0.6;
        lcd_cmd(0x01);
        lcd_cmd(0x80);
        lcd_string("TEMP SENSOR");
        lcd_cmd(0xC0);
        sprintf(buffer,"%4.1f",  temperature);
        lcd_string(buffer);
        lcd_data(0xDF);
        lcd_data('C');
        for(unsigned long i = 0; i < 50000;  i++)
        {
            ;
        }
    }
}
