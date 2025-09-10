#include "xc.h"
#include "../include/keypad.h"

static void kdelay_us(unsigned int us) // Microsecond delay
{
    while (us-- > 0) {
        asm("repeat #1598");
        asm("nop");
    }
}

void initKeypad(void) // Initialize keypad I/O and settings
{
    /* Make all analog pins digital */
    AD1PCFG |= 0x9FFF;

    /* Inputs on RA: RA1, RA2, RA3, RA4 (set bits = input) */
    TRISA |= 0x001E;

    /* RB12–RB15 as outputs (clear bits), others unchanged */
    TRISB &= 0x0FFF;

    /* RB4 and RB7 as inputs (set bits) if used elsewhere in design */
    TRISB |= 0x0090;

    /* Enable pull-ups on the column sense lines */
    CNPU2bits.CN29PUE = 1; /* RA3, pin 10 */
    CNPU2bits.CN30PUE = 1; /* RA2, pin 9  */
    CNPU1bits.CN3PUE  = 1; /* RA1, pin 11 */
    CNPU1bits.CN0PUE  = 1; /* RA4, pin 12 */
    CNPU2bits.CN24PUE = 1; /* (as in original code base) */

    /* Default rows high (inactive) */
    LATB |= 0xF000; /* RB12–RB15 high */
}

char readKeypadRAW(void) // Read a key from the keypad (raw, no debouncing)
{
    /* Ensure lower 12 bits preserved; clear RB12–RB15 row drivers */
    LATB &= 0x0FFF;

    /* ---- Row 1: drive RB14 high ---- */
    LATBbits.LATB14 = 1;
    kdelay_us(100);

    if (PORTAbits.RA3 == 0)      return '*';
    else if (PORTAbits.RA2 == 0) return '0';
    else if (PORTBbits.RB6 == 0) return '#';
    else if (PORTAbits.RA1 == 0) return 'D';

    /* ---- Row 2: RB15 high ---- */
    LATBbits.LATB14 = 0;
    LATBbits.LATB15 = 1;
    kdelay_us(100);

    if (PORTAbits.RA3 == 0)      return '7';
    else if (PORTAbits.RA2 == 0) return '8';
    else if (PORTBbits.RB6 == 0) return '9';
    else if (PORTAbits.RA1 == 0) return 'C';

    /* ---- Row 3: RB13 high ---- */
    LATBbits.LATB15 = 0;
    LATBbits.LATB13 = 1;
    kdelay_us(100);

    if (PORTAbits.RA3 == 0)      return '4';
    else if (PORTAbits.RA2 == 0) return '5';
    else if (PORTBbits.RB6 == 0) return '6';
    else if (PORTAbits.RA1 == 0) return 'B';

    /* ---- Row 4: RB12 high ---- */
    LATBbits.LATB13 = 0;
    LATBbits.LATB12 = 1;
    kdelay_us(100);

    if (PORTAbits.RA3 == 0)      return '1';
    else if (PORTAbits.RA2 == 0) return '2';
    else if (PORTBbits.RB6 == 0) return '3';
    else if (PORTAbits.RA1 == 0) return 'A';

    /* Deassert all rows */
    LATBbits.LATB12 = 0;

    /* No key detected */
    return '_';
}
