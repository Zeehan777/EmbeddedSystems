/*
 * File:   main.c
 * Author: Jeehan
 * Program Description: This program scrolls a number (10 digits+2 blanks) from left to right or right to left based on the switch press
 * Inputs: SW1--> left to right scroll
 *         SW2--> right to left scroll
 *         SW3--> start or stop 
 *         
 * Created on 23 May, 2026, 1:09 PM
 */


#include <xc.h>
#include"ssd_driver.h"
#include"dkp_driver.h"
#pragma config WDTE = OFF

static void init_config(void) {
    init_ssd();
    init_digital_keypad();
}

void main(void) {
    init_config();
    
    unsigned char Hex_Values[12]={ZERO,ONE,TWO,THREE,FOUR,FIVE,SIX,SEVEN,EIGHT,NINE,BLANK,BLANK};
    unsigned char index=0;
    unsigned char flag =1; 
    unsigned char prev_flag;
    unsigned char once=1;
    unsigned char key;
    unsigned long int delay=0;
    while(1) 
    {
            //CODE-BLOCK-1: This code block checks the key pressed and generates the flag
             key=read_digital_keypad();
             if(key==SW1)
             {
   
                 flag=1;
             }
             else if(key==SW2)
             {
                 flag=2;
                
             }else if((key==SW3)&&(once==1))
             {
                prev_flag=flag;
                flag=3;
                once=0;
             }else if((key==SW3)&&(once==0))
             { 
                flag=prev_flag;
                once=1;
             }
             
             
             
             //CODE-BLOCK-2: Based on the flag generated the scroll is displayed wither from left to right, 
             //right to left or it is paused
             if(flag==1)
             {
                 if(index<=9)
                 {
                      display_4_digits_starting_from_index(index,Hex_Values); 
                      
                          
                      index++;
                 }
                 else
                 {
                     index=0;
                 }
             }else if(flag==2)
              {
                  if(index!=0xFF)
                  {
                      display_4_digits_starting_from_index(index,Hex_Values);
                      
                
                      index--;
                  }
                  else
                  {
                     index=9;
                  }
             }else if(flag==3)
             {
                    display_4_digits_starting_from_index(index,Hex_Values);
                     
             }
            
    }
    return;
}
