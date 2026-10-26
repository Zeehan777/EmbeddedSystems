/*
 * File:   main.c
 * Author: Jeehan
 * Assignment 17 :
 *    Program Description: 
 *             After reset or power-on, the CLCD enters Preset Mode where 
 * the title is shown on line 1 and the user enters a message on line 2 using
 * keys(SW1--SW6) for character selection, accept, and backspace, with a blinking cursor.
 * Pressing Start begins marquee scrolling of the message with changeable direction, 
 * Start/Stop pauses scrolling, and Edit returns the system to Preset Mode anytime.

 * Created on 21 June, 2026, 6:17 PM
 */


#include <xc.h>
#pragma config WDTE = OFF
#define _XTAL_FREQ 20000000
#include "clcd.h"
#include "dkp_driver.h"
char num[17] = "0               ";
unsigned char count = 1;
unsigned char digit = '0';
unsigned char run = 0;
unsigned char key;
unsigned char i;
unsigned char SW1_SW2_flag=0;
unsigned char SW5_flag=0;
unsigned char left_flag = 1;
unsigned char paused_flag=0;
unsigned char right_flag=0;
unsigned char cursor_flag=0;
char temp;
void main()
{
    
    unsigned long int wait=50000;
    
    init_clcd();
    init_digital_keypad();
    clcd_print("Enter Number",LINE1);
    clcd_putch(num[0],LINE2);
    
    while(1)
    {
        
        key = read_digital_keypad();
        if(run == 0)
        {
            clcd_cursor_on();
          
             //increments the digit
             if(key==SW1)
             {
                  SW1_SW2_flag++;
                  clcd_cursor_off();
                  clcd_putch(digit,LINE2+count);
                  
                  digit++;
                  if(digit > '9') digit = '0';
                  clcd_putch(digit,LINE2+count);     
             }
            
            //decrements the digit
             if(key == SW2)
             {
                 SW1_SW2_flag++;
                 clcd_cursor_off();
                 clcd_putch(digit,LINE2+count);
                 digit = (digit == '0') ? '9' : digit - 1;
                 clcd_putch(digit,LINE2+count);
             }
             
            //changes the mode to "RUN MODE"
             if(key == SW3)
             {
                 
                clcd_cursor_off();
                run=1;
                left_flag=1;
                clcd_clear();
                continue;
             }
            
            //removes the characters, acts as backspace
             if(key==SW6)
             { 
                 clcd_cursor_off();
                 
                 if(SW1_SW2_flag)
                 {        
                    SW1_SW2_flag=0;
                    if(count>1)
                    {
                      clcd_putch(' ',LINE2+count);
                      clcd_putch(num[count-1],LINE2+count-1);
                    }
                    else
                    {
                      count=1;
                    } 
                    
                    continue;
                 }
                 
                 //if the digit is confirmed
                 if(count>1)
                 {   count--;
                     num[count]=' ';
                     clcd_putch(num[count],LINE2+count);
                     clcd_putch(num[count-1],LINE2+count-1);
                 }
                 else
                 {
                    count=1;
                 }
               
             }//end of backspace block
            
            //adds the number selected by the user to the display by incrementing the cursor position
             if(key==SW5)
             { 
                clcd_cursor_off(); 
                if(SW1_SW2_flag)
                {
                SW1_SW2_flag=0;
                num[count]=digit;
                count++;
                
                }
                
             }
            
             
        }
        else
        {
            clcd_print("RUN MODE", LINE1);
            clcd_print(num, LINE2); //num--> base address of "num[]" array
            
            if(key == SW4)
            { 
                run=0;
            
                clcd_clear();
                digit='0';
                count=1;
                clcd_print("Enter the num",LINE1);
                num[0]='0';
                for(unsigned char i=1;i<16;i++)num[i]=' ';
                clcd_putch(num[0],LINE2);
                continue;
            }
            
            if(key == SW1)
            {
                left_flag = 1;
                right_flag=0;
                paused_flag=0;
            }
            if(key == SW2)
            {
                left_flag = 0;
                right_flag=1;
                paused_flag=0;
            }
            if(key == SW3)
            {   
                paused_flag=!paused_flag;
                
            }
            
            
            
            __delay_ms(200);
            if(left_flag&&!paused_flag)
            {
                temp = num[0];
                for(i=0;i<15;i++)
                {
                    num[i] = num[i+1];
                }
                num[15] = temp;
                clcd_print(num,LINE2);
                continue;
                
            }
            
             if(right_flag&&!paused_flag)
            {
                temp = num[15];
                for(i=15;i>0;i--)
                {
                    num[i] = num[i-1];
                }
                num[0] = temp;
                 clcd_print(num,LINE2);
                continue;
                
            }
            
            if(paused_flag)
            {
                clcd_print(num,LINE2);
                
            }
            
        }
    }
}