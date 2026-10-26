#include <xc.h>
#include "dkp_driver.h"

void init_digital_keypad(void)
    {
    KEYPAD_PORT_DDR|=0x01;//setting the rb0 as input pin 
 
}

