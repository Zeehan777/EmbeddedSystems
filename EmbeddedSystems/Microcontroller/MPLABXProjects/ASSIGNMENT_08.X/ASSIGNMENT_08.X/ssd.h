/* 
 * File:   ssd.h
 * Author: Jeehan
 *
 * Created on May 27, 2026, 12:00 PM
 */

#ifndef SSD_H
#define	SSD_H


/* Peripherals Configuration */
/* Control lines */
#define SSD_CTRL_DDR         TRISA
#define SSD_CTRL             PORTA

/* SSD */
#define SSD_DDR              TRISD
#define SSD                  PORTD


/* Common Cathode Values for SSD */

#define ZERO            0x3F
#define ONE             0x06
#define TWO             0x5B
#define THREE           0x4F
#define FOUR            0x66
#define FIVE            0x6D
#define SIX             0x7D
#define SEVEN           0x07
#define EIGHT           0x7F
#define NINE            0x6F
#define DP              0x80


/* Values for SSD control lines */
#define SSD1             0x04
#define SSD2             0x08
#define SSD3             0x10
#define SSD4             0x20


static char values[10] = {ZERO, ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE};
static char ssd_ctrl_values[4] = {SSD1, SSD2, SSD3, SSD4};


void init_ssd();
void display_in_ssd(int data);
void display(unsigned char data[]);


#endif	/* SSD_H */

