/*
 * File:   ssd_driver.c
 * Author: Jeehan
 * Created on 24 April, 2026, 1:20 PM
 */


#include <xc.h>
#include"ssd_driver.h"



void init_ssd(void) {
    
    //Setting the required ports as OUTPUT ports
    SSD_CONTROL_PORT_DDR=SSD_CONTROL_PORT_DDR&0X03;
    SSD_DATA_PORT_DDR=0X00;
    
    
    //SETTING THE INITIAL STATES OF Ports so that initially all  DISPs will be OFF, and also the led segments will also be off
    SSD_DATA_PORT=0X00;//all led segments will be off
    SSD_CONTROL_PORT=SSD_CONTROL_PORT&0X03;// all displays will be off initially
}




void ssd_display(unsigned char *SSD)
{
   static unsigned char delay_m=0;
    static unsigned char i=0;
   
    if(delay_m++==10)//starts loading values from SSD4
    {
        
            
        if(i<=3)
        {
            SSD_CONTROL_PORT=(SSD_CONTROL_PORT&0X03)|(0X20>>i);
            SSD_DATA_PORT=SSD[i];
            i++;
        }
        else
        {
            i=0;
                
        }
    }
    
    
}


