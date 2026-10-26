/*
 * File:   main.c
 * Author: Jeehan
 *
 * Created on May 27, 2026, 12:06 PM
 */


#include <xc.h>
#include "main.h"
#include "ssd.h"

#pragma config WDTE = OFF

static void init_config(void) {

    SW_DDR = 1;
    init_ssd();
}

void main(void) {

    init_config();

    unsigned int cnt = 0;
    unsigned int delay = 0;
    
    while (1) {
        
        if(SW1 == 0){
            delay++;
        }
        
        else if(delay > 200){
            cnt = 0;
            delay = 0;
        }
        else if(delay > 0){
            cnt++;
            delay = 0;
        }
        
        
        display_in_ssd(cnt);
        
    }

    return;
}
