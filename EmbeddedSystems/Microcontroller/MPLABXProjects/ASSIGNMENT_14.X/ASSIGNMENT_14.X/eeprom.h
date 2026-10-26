/* 
 * File:   eeprom.h
 * Author: Dell
 *
 * Created on 7 June, 2026, 11:46 AM
 */

#ifndef EEPROM_H
#define EEPROM_H

void i2c_init(void);
void i2c_start(void);
void i2c_stop(void);
void i2c_write(unsigned char data);
unsigned char i2c_read(unsigned char ack);

void eeprom_write(unsigned char addr, unsigned char data);
unsigned char eeprom_read(unsigned char addr);

#endif