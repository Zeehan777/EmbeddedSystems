/* 
 * File:   main.h
 * Author: zeeha
 *
 * Created on 18 April, 2026, 7:46 PM
 */

#ifndef MAIN_H
#define MAIN_H

// LED array on PORTD
#define LED_ARRAY_DDR TRISD
#define LED_ARRAY     PORTD

// Switches on PORTB (active-low)
#define SW1 0x01   // RB0
#define SW2 0x02   // RB1
#define SW3 0x04   // RB2
#define SW4 0x08   // RB3

// Keypad read modes (example)
#define STATE 1

#endif /* MAIN_H */




