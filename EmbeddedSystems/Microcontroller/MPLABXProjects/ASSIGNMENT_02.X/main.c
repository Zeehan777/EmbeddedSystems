/*
 * File:   main.c
 * Author: Jeehan
 * Program description: 
 *     PERIPHERALs interfaced: LED1 ARRAY connected to PORTD, Switches (SW1 to SW4) connected to PORTB 
 *     This program runs:
 *         1.If SW1 is pressed ---> PATTERN1 (LED TRAIN in both directions ) 
 *               Note: for infinite times until other switch is pressed 
 *         2.If SW2 is pressed ---> PATTERN2 (Sequential turn on from left to right and turn off from left to right ) 
 *               Note: for infinite times until other switch is pressed
 *         3.If SW3 is pressed ---> PATTERN3 (Alternate LEDS toggle ) 
 *               Note: for infinite times until other switch is pressed
 *         4.If SW4 is pressed ---> PATTERN4 (Alternate NIBBLES toggle ) 
 *               Note: for infinite times until other switch is pressed
 * Created on 25 April, 2026, 9:42 AM
 */

#include<xc.h>
#pragma config WDTE = OFF
#include"dkp_driver.h"
#include"leds_driver.h"

static void init_config(void)
{
    init_LED1_ARRAY();//configures TRISD
    init_digital_keypad();//configures TRISB
}
void main()
{
    init_config();
    unsigned char key_pressed;//stores the value that is generated on keypad_port when a key is pressed
    unsigned char flag;
    unsigned long int delay=0;
    while(1)
    {
        key_pressed=read_digital_keypad();
        if(key_pressed==SW1)
        {
            LED1_ARRAY=0X00;
            flag=1;
        }
        else if(key_pressed==SW2)
        {
            LED1_ARRAY=0X00;
            flag=2;
        }
         else if(key_pressed==SW3)
        {
            LED1_ARRAY=0X55;
            flag=3;
        } else if(key_pressed==SW4)
        {
            LED1_ARRAY=0X0F;
            flag=4;
        } 
        
        if(delay++==70000)
        {
            delay=0;
            if(flag==1)
            {
              PATTERN1();      
            }else if(flag==2)
            {
                PATTERN2();
             }
            else if(flag==3)
            {
                PATTERN3();
             }else if(flag==4)
            {
                 PATTERN3();
             }
        }//end of delay
        
    }//end of while
    return;
}//END OF MAIN