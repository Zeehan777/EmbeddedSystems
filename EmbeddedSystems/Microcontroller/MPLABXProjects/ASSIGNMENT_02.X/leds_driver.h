/* 
 *File:   leds_driver.h
 *Author: Jeehan
 *Header file description:  
     This consists of MACROS for :
 *             1. PORTS connected to LED1 ARRAY and LED2 ARRAY 
 *             2. This consists of MACROS for a PORT'S DDR so that they can be configured as output ports 
 *             3. MACROS for individual pins connected to LED, so that it is easy to access only a individual.
 *                 Example: RB0 is connected to LED2.1, 
 *                          So, we gave a MACRO for it as LED2_1
 * Note: Here we are considering the interfacing circuit to be sourcing circuit
 * Created on 25 April, 2026, 9:45 AM
 */

#ifndef LEDS_DRIVER_H
#define	LEDS_DRIVER_H

#define LED1_ARRAY_DDR TRISD
#define LED2_ARRAY_DDR TRISB

#define LED1_ARRAY PORTD 
#define LED2_ARRAY PORTB

#define LED1_1 RD0
#define LED1_2 RD1
#define LED1_3 RD2
#define LED1_4 RD3
#define LED1_5 RD4
#define LED1_6 RD5
#define LED1_7 RD6
#define LED1_8 RD7

#define LED2_1 RB0
#define LED2_2 RB1
#define LED2_3 RB2
#define LED2_4 RB3
#define LED2_5 RB4
#define LED2_6 RB5
#define LED2_7 RB6
#define LED2_8 RB7

#define ON 1
#define OFF 0


void init_LED1_ARRAY(void);
void init_LED2_ARRAY(void);
void init_BOTH_ARRAYS(void);

void PATTERN1(void);
void PATTERN2(void);
void PATTERN3(void);
void PATTERN4(void);//performs led train poeration on LED_ARRAY from left to right direction only


#endif	/* LEDS_DRIVER_H */

