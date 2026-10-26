#include <xc.h>
#include "clcd.h"
#include <string.h>
#include <stdint.h>


/* Two display buffers */
extern char str1[LINE_LEN + 1];
extern char str2[LINE_LEN + 1];
/*stores Current position across the virtual 32-char window */
extern uint8_t pos;     /* 0-15 -> Line1 | 16-31 -> Line2 */



extern volatile uint8_t refresh_flag;

/* Scroll: str2 -> str1, clear str2, reset pos to Line2 start */
static void scroll(void)
{
    uint8_t i;
    strcpy(str1, str2);
    for (i = 0; i < LINE_LEN; i++) str2[i] = ' ';
    str2[LINE_LEN] = '\0';
    pos = LINE_LEN;     /* next char -> Line2, col 0 */
}



void __interrupt() isr(void)
{
  
    if(RCIF)
    {
        
        RB0=1;
        RCIF=0;
        if(OERR) { CREN=0; CREN=1; }
        
        unsigned char ch = RCREG;
        
        if(ch == '\r' || ch == '\n') return;
        
        if(pos >= (LINE_LEN * 2))
            scroll();
        
        if(pos < LINE_LEN)
            str1[pos] = ch;
        else
            str2[pos - LINE_LEN] = ch;
        
        pos++;
        refresh_flag = 1;  
    }

}