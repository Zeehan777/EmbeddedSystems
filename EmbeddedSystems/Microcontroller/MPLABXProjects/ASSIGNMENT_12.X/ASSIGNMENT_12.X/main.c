/*
 * File:   main.c
 * Author: Dell
 *
 * Created on 8 June, 2026, 6:56 PM
 */


#include <xc.h>
#include "clcd.h"
#include "matrix_keypad.h"

#pragma config WDTE = OFF

#define LED RB5

void delay(unsigned int d)
{
    while(d--);
}

unsigned char password[8] = {1,2,1,1,1,1,1,1};
unsigned char user[8];

void main(void)
{
    unsigned char key;
    unsigned char index = 0;
    unsigned char attempts = 0;
    unsigned char i;
    unsigned char correct;

    TRISB5 = 0;
    LED = 0;

    init_clcd();
    init_matrix_keypad();

    clcd_print("ENTER PASSWORD", LINE1(0));

    while(1)
    { 
        if(index < 8)
        {
        clcd_putch('_', LINE2(index));

        for(unsigned int i = 0; i < 50000; i++);

        clcd_putch(' ', LINE2(index));

        for(unsigned int i = 0; i < 50000; i++);
        }

        key = read_matrix_keypad(STATE);

        if(key == 1 || key == 2)
        {
            user[index] = key;

            clcd_putch('*', LINE2(index));

            index++;

            while(read_matrix_keypad(LEVEL) != ALL_RELEASED);

            if(index == 8)
            {
                correct = 1;

                for(i = 0; i < 8; i++)
                {
                    if(user[i] != password[i])
                    {
                        correct = 0;
                        break;
                    }
                }

                if(correct)
                {
                    clcd_print("ACCESS GRANTED", LINE1(0));
                    clcd_print("WELCOME", LINE2(0));

                    while(1);
                }
                else
                {
                    attempts++;

                    clcd_print("WRONG PASSWORD", LINE1(0));
                    clcd_print("TRY AGAIN", LINE2(0));

                    /* LED Blink */
                    for(unsigned int j = 0; j < attempts * 5; j++)
                    {
                        LED = 1;
                        delay(30000 / attempts);

                        LED = 0;
                        delay(30000 / attempts);
                    }

                    if(attempts > 5)
                    {
                        LED = 1;

                        clcd_print("SYSTEM LOCKED", LINE1(0));
                        clcd_print("RESET BOARD", LINE2(0));

                        while(1);
                    }

                    index = 0;

                    clcd_print("ENTER PASSWORD", LINE1(0));
                    clcd_print("                ", LINE2(0));
                }
            }
        }
    }
}