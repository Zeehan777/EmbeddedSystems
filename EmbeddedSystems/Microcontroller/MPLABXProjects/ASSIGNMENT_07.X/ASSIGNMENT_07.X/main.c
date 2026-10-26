/*
 * File:   main.c
 * Author: Jeehan
 *Program Description: This program makes SSDs display time in 24 hours format
 *                     But initially or when MCU is turned on the SSDs start displaying time 12:00
 * 
 *        Note:
 *        SSD 1 and 2--> HOURS 
 *        SSD 3 and 4--> MINUTES
 *        TIMER1     --> used to generate 1 minute delay , PRESCALER = 1:8,no of overflows=750
 * Created on 15 May, 2026, 2:38 PM
 */


#include <xc.h>
#pragma config WDTE = OFF
#include"timers.h"
#include"ssd_driver.h"
#include"main.h"//contains declaration of global variable "flag"

volatile unsigned char flag = 0;

static void init_config(void) 
{
    //configuring the timer1
    init_timer1();
    
    //CONFIGURING THE SSD PORTS
    init_ssd();
    
    //ENABLING THE INTERRUPT for TIMER1 overflow
    TMR1IE  = 1; //Enables the interrupt for timer1 overflow
    PEIE = 1;
    GIE=1;//Enabling the master switch
    
}


void main(void)
{
    init_config();
    unsigned int time=1200;
    unsigned int time_dup;
    unsigned char SSD[4]={ZERO,ZERO,TWO|0x80,ONE};
    
    TMR1ON=1;
   
    while (1) 
    {
        ssd_display(SSD);
      
       if(flag)
        {
           
           flag=0;
           
            if(time%100==59)
            {
                if(time/100==23)
                    time=0;
                else
                    time=time+41;
            }
            else
            {
                time++;
            }
           time_dup=time;
            
            SSD[0]=HEX_VALUES[time_dup%10];//displays least significant digit on SSD4
            time_dup=time_dup/10;
            SSD[1]=HEX_VALUES[time_dup%10];//displays digit on SSD3
            time_dup=time_dup/10;
            
            if(time%2)
            SSD[2]=HEX_VALUES[time_dup%10];//displays digit on SSD2
            else
            SSD[2]=HEX_VALUES[time_dup%10]|0x80;
            
            time_dup=time_dup/10;
            SSD[3]=HEX_VALUES[time_dup%10];//displays digit on SSD1
            
 
        }        
        
     
 
    }
    return;
}
