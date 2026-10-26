#include <xc.h>
#include "dkp_driver.h"

void init_digital_keypad(void)
 {
    //configuring PORT B as input port
    KEYPAD_PORT_DDR|=INPUT_PINS;//configuring only 6 pins of keypad port(portb) as input pins, 
    //thats why we are using bitwise operators to access only those 6 pins
    
}


unsigned char read_digital_keypad()
{
  return KEYPAD_PORT&INPUT_PINS;  
}
