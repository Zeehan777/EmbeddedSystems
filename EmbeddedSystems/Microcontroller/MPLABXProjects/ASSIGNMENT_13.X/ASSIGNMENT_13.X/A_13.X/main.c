/*
 * File:   main.c
 * Author: Jeehan
 *
 * Created on May 26, 2026, 1:52 PM
 */
#include <xc.h>
#pragma config FOSC = HS, WDTE = OFF, PWRTE = OFF, BOREN = ON, LVP = OFF
unsigned char display_array[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
unsigned int val = 0;
unsigned char a, b, c, d;
unsigned int delayVal = 0;
int delayLoop = 0;
void eeprom_write(unsigned char addr, unsigned char data)
{
    EEADR = addr;     
    EEDATA = data;       
    EECON1bits.EEPGD = 0; 
    EECON1bits.WREN = 1;  
    INTCONbits.GIE = 0;
    EECON2 = 0x55;
    EECON2 = 0xAA;
    EECON1bits.WR = 1;
    INTCONbits.GIE = 1;
    while(EECON1bits.WR); 
    EECON1bits.WREN = 0;  
}
unsigned char eeprom_read(unsigned char addr)
{
    EEADR = addr;     
    EECON1bits.EEPGD = 0; 
    EECON1bits.RD = 1;    
    return EEDATA;        
}
void main(void)
{
    TRISD = 0x00;
    PORTD = 0x00;
    TRISA = TRISA & 0xC3;
    PORTA = PORTA & 0xC3;  
    TRISBbits.TRISB1 = 1;
    unsigned char highByte = eeprom_read(0x00);
    unsigned char lowByte = eeprom_read(0x01);
    val = (highByte << 8) | lowByte;
    if (val > 9999)
    {
        val = 0;
    }
    while (1)
    {
        a = (unsigned char)(val / 1000);
        b = (unsigned char)((val / 100) % 10);
        c = (unsigned char)((val / 10) % 10);
        d = (unsigned char)(val % 10);
        delayVal++;
        if (delayVal >= 150) 
        {
            delayVal = 0;
            val++;        
            if (val > 9999)
            {
                val = 0;  
            }
        }
        // 1-digit
        PORTA = PORTA & 0xC3; 
        PORTD = display_array[a];
        PORTA = PORTA | 0x04;
        for (delayLoop = 0; delayLoop < 100; delayLoop++);
        // 2-digit
        PORTA = PORTA & 0xC3; 
        PORTD = display_array[b];
        PORTA = PORTA | 0x08;
        for (delayLoop = 0; delayLoop < 100; delayLoop++);
        //3 digit
        PORTA = PORTA & 0xC3; 
        PORTD = display_array[c];
        PORTA = PORTA | 0x10;
        for (delayLoop = 0; delayLoop < 100; delayLoop++);
        // 4th digit
        PORTA = PORTA & 0xC3; 
        PORTD = display_array[d];
        PORTA = PORTA | 0x20;
        for (delayLoop = 0; delayLoop < 100; delayLoop++);
        if (PORTBbits.RB1 == 0)
        {
            unsigned char tempHigh = (unsigned char)((val >> 8) & 0xFF);
            unsigned char tempLow = (unsigned char)(val & 0xFF);
            eeprom_write(0x00, tempHigh);
            eeprom_write(0x01, tempLow);
            while (PORTBbits.RB1 == 0)
            {
                PORTA = PORTA & 0xC3; PORTD = display_array[a]; PORTA = PORTA | 0x04;
                for (delayLoop = 0; delayLoop < 100; delayLoop++);
                PORTA = PORTA & 0xC3; PORTD = display_array[b]; PORTA = PORTA | 0x08;
                for (delayLoop = 0; delayLoop < 100; delayLoop++);
                PORTA = PORTA & 0xC3; PORTD = display_array[c]; PORTA = PORTA | 0x10;
                for (delayLoop = 0; delayLoop < 100; delayLoop++);
                PORTA = PORTA & 0xC3; PORTD = display_array[d]; PORTA = PORTA | 0x20;
                for (delayLoop = 0; delayLoop < 100; delayLoop++);
            }
        }
    }
}