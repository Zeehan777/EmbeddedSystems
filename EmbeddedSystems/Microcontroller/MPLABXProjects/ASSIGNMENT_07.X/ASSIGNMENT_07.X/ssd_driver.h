/* 
 * File:   main.h
 * Author: Jeehan
 * Program Description: This header file contains MACROS for hex values that have to be loaded into 
 * the DATA PORT to generate a number 
 * Created on 22 April, 2026, 8:52 PM
 */

#ifndef SSD_DRIVER_H
#define	SSD_DRIVER_H
#define SSD_CONTROL_PORT_DDR TRISA
#define SSD_CONTROL_PORT PORTA
#define DISP1_ON 0X08
#define DISP2_ON 0X04
#define DISP3_ON 0X02
#define DISP4_ON 0X01
#define ALL_OFF

#define CONTROL_LINES 0x03
#define SSD_DATA_PORT_DDR TRISD
#define SSD_DATA_PORT PORTD
#define ZERO 0X3F
#define ONE 0X06
#define TWO 0X5B
#define THREE 0X4F
#define FOUR 0X66
#define FIVE 0X6D
#define SIX 0X7D
#define SEVEN 0X07
#define EIGHT 0X7F
#define NINE 0x6F
#define BLANK 0x08


void init_ssd(void);

//void display_given_num_for_1_sec(unsigned int num,unsigned char *Hex_Values);

void ssd_display(unsigned char *SSD);//displays the given num

unsigned char HEX_VALUES[12]={ZERO,ONE,TWO,THREE,FOUR,FIVE,SIX,SEVEN,EIGHT,NINE,BLANK,BLANK};


#endif	/* MAIN_H */

