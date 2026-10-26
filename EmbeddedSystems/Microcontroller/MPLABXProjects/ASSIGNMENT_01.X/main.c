/*
 * File:   main.c
 * Author: zeeha
 *
 * Created on 18 April, 2026, 5:16 PM
 */


/*
 * File:   main.c
 * Author: Jeehan
 *
 * Created on 27 April, 2026
 */

#include <xc.h>
#include <stdbool.h>
#include "main.h"

#define _XTAL_FREQ 20000000

// Globals
int i = 0;
int flag = 0;
char key;

// Non-blocking delay counter
volatile unsigned int delay_counter = 0;

void start_delay(unsigned int ticks) {
    delay_counter = ticks;
}
bool delay_done(void) {
    if(delay_counter) {
        delay_counter--;
        return false;
    }
    return true;
}

// Prototype for keypad driver
char read_digital_keypad(char mode);

// Pattern prototypes
void pattern1(void);
void pattern2(void);
void pattern3(void);
void pattern4(void);

void main(void) {
    LED_ARRAY_DDR = 0x00;   // LEDs output
    TRISB = 0x0F;           // RB0?RB3 inputs
    LED_ARRAY = 0x00;       // All LEDs OFF

    while(1) {
        // Read the key (edge triggered)
        key = read_digital_keypad(STATE);

        if (key == SW1) {
            flag = 1;
            LED_ARRAY = 0x00;
            i = 0;
        }
        else if (key == SW2) {
            flag = 2;
            LED_ARRAY = 0x00;
            i = 0;
        }
        else if (key == SW3) {
            flag = 3;
            LED_ARRAY = 0x55; // alternating start
            i = 0;
        }
        else if (key == SW4) {
            flag = 4;
            LED_ARRAY = 0x0F; // nibble start
            i = 0;
        }

        // Dispatch to pattern
        if (flag == 1) pattern1();
        else if (flag == 2) pattern2();
        else if (flag == 3) pattern3();
        else if (flag == 4) pattern4();
    }
}

// Pattern-1: Left to Right then Right to Left
void pattern1(void) {
    if(delay_done()) {
        if (i < 8) {
            LED_ARRAY = (unsigned char)(1 << i);
            i++;
        }
        else if (i < 16) {
            LED_ARRAY = (unsigned char)(1 << (15 - i));
            i++;
        }
        else {
            i = 0;
        }
        start_delay(5000);
    }
}

// Pattern-2: Glow left to right, then OFF left to right
void pattern2(void) {
    if(delay_done()) {
        if (i < 8) {
            LED_ARRAY |= (unsigned char)(1 << i);
            i++;
        }
        else if (i < 16) {
            LED_ARRAY &= (unsigned char)~(1 << (i - 8));
            i++;
        }
        else {
            i = 0;
        }
        start_delay(5000);
    }
}

// Pattern-3: Alternate blinking LEDs
void pattern3(void) {
    if(delay_done()) {
        LED_ARRAY = ~LED_ARRAY; // toggle pattern
        start_delay(10000);
    }
}

// Pattern-4: Nibble-wise blinking
void pattern4(void) {
    if(delay_done()) {
        LED_ARRAY = ~LED_ARRAY; // toggle nibbles
        start_delay(15000);
    }
}