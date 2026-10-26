/*
 * File:   lcd.c
 * Author: Jeehan
 *
 * Created on June 8, 2026, 11:27 AM
 */

#include <xc.h>
#include "lcd.h"
#define LCD_EN PORTEbits.RE1 // lcd Connection  
#define LCD_RS PORTEbits.RE2
void lcd_write(unsigned char data)
{
    PORTD = data;
}
void lcd_cmd(unsigned char cmd)
{
    LCD_RS = 0;
    lcd_write(cmd);
    LCD_EN = 1;
    for(unsigned int i = 0; i < 1000; i++)
    {
        ;
    }
    LCD_EN = 0;
    for(unsigned int i = 0; i < 1000; i++)
    {
        ;
    }
}
void lcd_data(unsigned char data)
{
    LCD_RS = 1;
    lcd_write(data);
    LCD_EN = 1;
    for(unsigned int i = 0; i < 1000; i++)
    {
        ;
    }
    LCD_EN = 0;
    for(unsigned int i = 0; i < 1000; i++)
    {
        ;
    }
}
void lcd_string(char *str)
{
    while(*str != '\0')
    {
        lcd_data(*str);
        str++;
    }
}
void lcd_init(void)
{
    TRISD = 0x00;
    TRISEbits.TRISE1 = 0;
    TRISEbits.TRISE2 = 0;
    PORTD = 0x00;
    LCD_EN = 0;
    LCD_RS = 0;
    for(unsigned int i = 0; i < 5000; i++)
    {
        ;
    }
    lcd_cmd(0x38);
    lcd_cmd(0x0C);
    lcd_cmd(0x01);
    lcd_cmd(0x06);
    lcd_cmd(0x80);
}