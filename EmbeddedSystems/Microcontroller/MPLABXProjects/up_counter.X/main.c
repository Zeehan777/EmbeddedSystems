/*
 * File:   main.c
 * Author: zeeha
 *
 * Created on 23 April, 2026, 8:33 PM
 */


#include <xc.h>
#include "ssd.h"
#pragma config WDTE = OFF

static void init_config(void) {
    
    init_ssd();


}

void main(void) {
    unsigned char ssd[4];
    unsigned int  count = 0, delay = 0; // 9999
    unsigned char digits[] = {ZERO, ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE};
                            // 0     1    2     3      4     5    6      7      8     9
    init_config();
    while (1) {
        
        if(delay++ == 10)
        {
            if(++count == 9999)
            {
                count = 0;
            }
            delay = 0;
        }
        //count = 1023  // 0 to 9999
                ssd[0]= digits[count / 1000];  // 1
                ssd[1]= digits[(count / 100) % 10]; //0
                ssd[2]= digits[(count / 10) % 10]; //1023 - 102
                ssd[3]= digits[count % 10]; //1023 % 10 = 3 
             
        
        
        display(ssd);
    }
    return;
}
