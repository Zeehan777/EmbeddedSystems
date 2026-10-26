#include <xc.h>
#include "dkp_driver.h"

void init_digital_keypad(void)
    {
    KEYPAD_PORT_DDR|=0X3F;//setting the rb0 to rb5 pins as input pins 
 
}


unsigned char read_digital_keypad(void)
{
  return KEYPAD_PORT&0X3F;   
}
