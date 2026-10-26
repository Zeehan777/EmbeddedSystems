/*
 * File:   eeprom.c
 * Author: Dell
 *
 * Created on 7 June, 2026, 11:48 AM
 */


#include <xc.h>
#include "eeprom.h"

#define EEPROM_ADDR 0xA0

void i2c_init(void)
{
    SSPCON = 0x28;
    SSPCON2 = 0x00;
    SSPADD = 49;   // for 100kHz @ 20MHz (hardware fixed value)
    SSPSTAT = 0;
}

void i2c_wait(void)
{
    while((SSPSTAT & 0x04) || (SSPCON2 & 0x1F));
}

void i2c_start(void)
{
    i2c_wait();
    SEN = 1;
}

void i2c_stop(void)
{
    i2c_wait();
    PEN = 1;
}

void i2c_write(unsigned char data)
{
    i2c_wait();
    SSPBUF = data;
}

unsigned char i2c_read(unsigned char ack)
{
    unsigned char temp;
    i2c_wait();
    RCEN = 1;
    i2c_wait();
    temp = SSPBUF;
    i2c_wait();
    ACKDT = ack ? 0 : 1;
    ACKEN = 1;
    return temp;
}

/* WRITE */
void eeprom_write(unsigned char addr, unsigned char data)
{
    i2c_start();
    i2c_write(EEPROM_ADDR);
    i2c_write(addr);
    i2c_write(data);
    i2c_stop();

    // simple delay loop (NO __delay_ms)
    for(int i=0;i<3000;i++);
}

/* READ */
unsigned char eeprom_read(unsigned char addr)
{
    unsigned char data;

    i2c_start();
    i2c_write(EEPROM_ADDR);
    i2c_write(addr);

    i2c_start();
    i2c_write(EEPROM_ADDR | 1);
    data = i2c_read(0);
    i2c_stop();

    return data;
}