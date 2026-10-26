#include "main.h"

void init_adc(void)
{
    ADCON0 = 0x41; //ADC ON
    ADCON1 = 0x8E; 
}

unsigned int read_adc(void)
{
    GO_nDONE = 1;
    while(GO_nDONE);
    
    return (((unsigned int)ADRESH << 8) | ADRESL);
}
