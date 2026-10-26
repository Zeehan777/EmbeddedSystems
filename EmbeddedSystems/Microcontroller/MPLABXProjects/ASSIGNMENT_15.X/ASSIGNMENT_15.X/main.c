/*
 * File:   main.c
 * Author: Vivek Krishna
 * Project Description: In this project LED blinks for 5 times ,simultaneously SSDs display a number.
 *                      After LED blinks for 5 times, the system goes to SLEEP mode
 *                      The system will wake up SW1 is pressed.
 * Created on 6 May, 2026, 12:08 PM
 */


#include <xc.h>
#include"ssd_driver_2.h"
#include"main.h"//contains macros for ports connected to LED2_8 amd SW1 switch
#include"external_interrupt.h"
#pragma config WDTE = OFF



static void init_config(void) 
{
    SW1_DDR_PIN=1;   //TRISB0
    
    LED2_8_DDR_PIN=0;  //8th LED of LED ARRAY 2
    LED2_8=0;          //RB7 LED
    
    init_ssd();
    GIE=1;         //this is like a main switch that lets us enable or disable all the interrupts from main itself
    init_ext_int(); //lets us enable and configure external interrupt
}

void main(void) {
    init_config();
    unsigned char i=1;
    int num=1234;
    while (1) 
    {
        
        for(unsigned long int delay_1s=100000;delay_1s--;)
        {
            ssd_display(num);
            
        }   
               
            
        if(i<=5)
         {
            i++;
            LED2_8=!LED2_8;
         }
         else
         {
            INTF=0;
            SLEEP();
            i=1;
         }
       
       
    }
    return;
}
