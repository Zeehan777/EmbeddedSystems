/*
 * File:   main.c
 * Author: Jeehan
 *
 * Created on 7 June, 2026, 11:51 AM
 */


#include <xc.h>
#include "digital_keypad.h"
#include "ssd.h"
#include "eeprom.h"

#pragma config WDTE = OFF

unsigned char ssd[4];

unsigned int count;
unsigned int press = 0;

static void init_config(void)
{
    init_digital_keypad();
    init_ssd_control();
    i2c_init();
}

void main(void)
{
    unsigned char key;

    init_config();

    /* restore from EEPROM */
    count = eeprom_read(0x00);
    count |= ((unsigned int)eeprom_read(0x01) << 8);

    if(count > 9999)
        count = 0;

    while(1)
    {
        key = read_digital_keypad(LEVEL);

        /* SW1 */
        if(key == SW1)
        {
            press++;

            if(press > 2000)
            {
                count = 0;
            }
        }
        else
        {
            if(press > 0 && press < 2000)
            {
                count++;

                if(count > 9999)
                    count = 0;
            }

            press = 0;
        }

        /* SW2 STORE */
        if(key == SW2)
        {
            eeprom_write(0x00, count & 0xFF);
            eeprom_write(0x01, count >> 8);

            while(read_digital_keypad(LEVEL) == SW2);
        }

        /* SSD */
        ssd[0] = count / 1000;
        ssd[1] = (count / 100) % 10;
        ssd[2] = (count / 10) % 10;
        ssd[3] = count % 10;

        display(ssd);
    }
}