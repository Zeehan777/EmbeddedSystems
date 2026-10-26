/*
 * File:   ssd_driver.c
 * Author: vivek
 * Created on 24 April, 2026, 1:20 PM
 */


#include <xc.h>
#include"ssd_driver_2.h"


void init_ssd(void) {
    
    //Setting the required ports as OUTPUT ports
    SSD_CONTROL_PORT_DDR=SSD_CONTROL_PORT_DDR&0X03;
    SSD_DATA_PORT_DDR=0X00;
    
    
    //SETTING THE INITIAL STATES OF Ports so that initially all  DISPs will be OFF, and also the led segments will also be off
    SSD_DATA_PORT=0X00;//all led segments will be off
    SSD_CONTROL_PORT=SSD_CONTROL_PORT&0X03;// all displays will be off initially
}




void ssd_display(int num)
{
    static int dup_num;
    static int delay_m=1;
    static unsigned char i=0;
    if(delay_m++==200)
    {
        delay_m=0;
        if(i==0)
            dup_num=num;
        if(i<=3)
        {
            
            SSD_CONTROL_PORT=(SSD_CONTROL_PORT&0x03)|(0x20>>i); //turning on ith SSD from right side
            SSD_DATA_PORT=HEX_VALUES[dup_num%10];
            dup_num=dup_num/10;
            i++;
        }
        else 
        {
            i=0;
        }
    }
}


