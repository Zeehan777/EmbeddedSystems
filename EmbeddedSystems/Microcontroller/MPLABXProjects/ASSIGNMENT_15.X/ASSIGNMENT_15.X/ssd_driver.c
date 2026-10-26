/*
 * File:   ssd_driver.c
 * Author: vivek
 *
 * Created on 24 April, 2026, 1:20 PM
 */


#include <xc.h>
#include"ssd_driver.h"
#include"dkp_driver.h"


void init_ssd(void) {
    
    //Setting the required ports as OUTPUT ports
    SSD_CONTROL_PORT_DDR=SSD_CONTROL_PORT_DDR&0X03;
    SSD_DATA_PORT_DDR=0X00;
    
    
    //SETTING THE INITIAL STATES OF Ports so that initially all  DISPs will be OFF, and also the led segments will also be off
    SSD_DATA_PORT=0X00;//all led segments will be off
    SSD_CONTROL_PORT=SSD_CONTROL_PORT&0X03;// all displays will be off
}





void display_4_digits_starting_from_index(unsigned char index,unsigned char *Hex_Values)
{
    
    //CODE-BLOCK-1: This code block generates a number using the 4 DISPLAYS and holds it for one sec.
    unsigned char i=0;
    unsigned int delay_d=0;
    
    
    for(unsigned long int delay=200000;delay--;)//holds the number for 2s
    {
        
        if(delay_d++==400)//holds a digit for 400 
        {
            delay_d=0;
            
            if(i<=3)
            {   SSD_CONTROL_PORT=(SSD_CONTROL_PORT&0X03)|(0X04<<i);
                SSD_DATA_PORT=Hex_Values[(index+i)%12];
                i++;
            }
            else
            {
                i=0;
            }
        }
    }   
}
 


