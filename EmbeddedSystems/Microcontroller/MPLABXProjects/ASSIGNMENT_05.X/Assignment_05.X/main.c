/*
 * File:   main.c
 * Author: Jeehan
 * Assignment 5 :
 *    Program Description: 
 *     As soon as the board is powered on or reset, The LED should glow with 50% Duty Cycle (i.e the glow, half of its maximum intensity).
The Increment Brightness Input should increase the Duty Cycle upto 100% (Total ON)
The Decrement Brightness Input should decrease the Duty Cycle to 0% (Total OFF)

 *             
 * Created on 21 June, 2026, 4:00 PM
 */


#include <xc.h>

int duty = 50;
int i = 0;
long delay;

void __interrupt() my_isr()
{
    if (TMR0IF == 1)
    {
        TMR0 = 6;

        i++;

        if (i >= 100)
        {
            i = 0;
        }

        if (i < duty)
        {
            RD0 = 1;
        }
        else
        {
            RD0 = 0;
        }

        TMR0IF = 0;
    }
}

void main()
{
    TRISD = 0x00;      // RD0 output
    PORTD = 0x00;

    TRISB = 0x03;      // RB0 and RB1 input

    OPTION_REG = 0x01;

    TMR0 = 6;

    TMR0IE = 1;
    GIE = 1;

    while (1)
    {
        if (RB0 == 0)
        {
            duty++;

            if (duty > 100)
            {
                duty = 100;
            }

            for (delay = 0; delay < 5000; delay++);
        }

        if (RB1 == 0)
        {
            duty--;

            if (duty < 0)
            {
                duty = 0;
            }

            for (delay = 0; delay < 5000; delay++);
        }
    }
}