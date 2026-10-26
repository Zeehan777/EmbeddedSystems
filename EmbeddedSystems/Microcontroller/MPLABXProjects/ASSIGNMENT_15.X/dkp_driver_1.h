/* 
 * File:   digital_keypad.h
 * Author: ELURI VIVEK KRISHNA
 * Program Description: Contains the macros ports, values generated when a switch is pressed
 * Created on 15 April, 2020, 8:22 PM
 */

#ifndef DKP_DRIVER_H
#define	DKP_DRIVER_H


#define LEVEL                   0
#define STATE                   1

#define KEYPAD_PORT             PORTB
#define KEYPAD_PORT_DDR         TRISB

#define INPUT_PINS             0x3F

#define SW1                     0x3E
#define SW2                     0x3D
#define SW3                     0x3B
#define SW4                     0x37
#define SW5                     0x2F
#define SW6                     0x1F

#define ALL_RELEASED            0x3F

unsigned char read_digital_keypad(void);

void init_digital_keypad(void);

#endif	/* DIGITAL_KEYPAD_H */

