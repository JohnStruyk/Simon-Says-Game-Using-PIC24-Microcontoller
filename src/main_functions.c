#include "xc.h"
#include "../include/main_functions.h"

void led_setup(void) // Initialize LED settings
{
    CLKDIVbits.RCDIV = 0;   // 16 MHz
    AD1PCFG = 0x9FFF;       // all digital
    TRISAbits.TRISA4 = 0;   // RA4 as output
    LATA = 0xFFFF;          // default high
}

void delay(unsigned int ms) // Millisecond delay
{
    while (ms-- > 0) {
        asm("repeat #15998");
        asm("nop");
    }
}

void writeColor(int r, int g, int b) // Send RGB color to LED strip
{
    for (int i = 7; i >= 0; i--) {
        if ((r >> i) & 1) {
            write_1();
        } else {
            write_0();
        }
    }
    for (int i = 7; i >= 0; i--) {
        if ((g >> i) & 1) {
            write_1();
        } else {
            write_0();
        }
    }
    for (int i = 7; i >= 0; i--) {
        if ((b >> i) & 1) {
            write_1();
        } else {
            write_0();
        }
    }
    bsv_wait_100us();
}
