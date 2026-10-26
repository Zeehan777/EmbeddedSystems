
#ifndef MAIN_H
#define	MAIN_H

#include <xc.h>

#define LED  RD0

extern unsigned char duty;
extern unsigned char pwm_count;

void init_config(void);
void init_adc(void);
unsigned int read_adc(void);
void init_timer0(void);

#endif	/* MAIN_H */


