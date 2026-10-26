
#include"dkp_driver.h"
#include<xc.h>
void init_digital_keypad(void)
 {
    //configuring PORT D as input port
    KEYPAD_PORT_DDR|=INPUT_PINS;//configuring only 6 pins of keypad port(portb) as input pins, 
    //thats why we are using bitwise operators to access only those 6 pins
    
}


unsigned char read_digital_keypad(void)
{
    unsigned char key = KEYPAD_PORT & INPUT_PINS;
   
   
    if(key!= ALL_RELEASED)
    {
        while((KEYPAD_PORT & INPUT_PINS) != ALL_RELEASED); // wait release
        return key;
    }
    return ALL_RELEASED;
}