/* 
 * File:   ssd.h
 * Author: zeeha
 *
 * Created on 23 April, 2026, 8:08 PM
 */

#ifndef SSD_H
#define	SSD_H

#define MAX_SSD_CNT             4

#define SSD_DATA_PORT_DDR   TRISD   // Data direction register
#define SSD_DATA_PORT       PORTD   // Data port

#define SSD_CONTROL_PORT_DDR TRISA  // Control direction register
#define SSD_CONTROL_PORT     PORTA  // Control port


/* For Common Cathode Display */
#define ZERO   0x3F
#define ONE    0x06
#define TWO    0x5B
#define THREE  0x4F
#define FOUR   0x66
#define FIVE   0x6D
#define SIX    0x7D
#define SEVEN  0x07
#define EIGHT  0x7F
#define NINE   0X6F
#define DOT    0x80



void init_ssd(void);
void display(unsigned char data[]);

#endif	/* SSD_H */

