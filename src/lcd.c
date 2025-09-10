#include "xc.h"
#include "../include/lcd.h"

void pic24_init(void) // Initialize PIC24 settings (clock, pins)
{
    _RCDIV = 0;        // 16 MHz
    AD1PCFG = 0xFFFF;  // all digital
}

void delay_ms(unsigned int ms) // Millisecond delay
{
    while (ms-- > 0) {
        asm("repeat #15998");
        asm("nop");
    }
}

void lcd_cmd(char package) // Send command to LCD
{
    // START
    IFS3bits.MI2C2IF = 0;
    I2C2CONbits.SEN = 1;
    while (I2C2CONbits.SEN == 1);

    // Address + Write
    IFS3bits.MI2C2IF = 0;
    I2C2TRN = 0b01111100;
    while (IFS3bits.MI2C2IF == 0);

    // Control byte (command)
    IFS3bits.MI2C2IF = 0;
    I2C2TRN = 0b00000000;
    while (IFS3bits.MI2C2IF == 0);

    // Data byte
    IFS3bits.MI2C2IF = 0;
    I2C2TRN = package;
    while (IFS3bits.MI2C2IF == 0);

    // STOP
    IFS3bits.MI2C2IF = 0;
    I2C2CONbits.PEN = 1;
    while (I2C2CONbits.PEN == 1);
    IFS3bits.MI2C2IF = 0;
}

void lcd_init(void) // Initialize LCD
{
    I2C2BRG = 157;             // 100 kHz @ Fcy ~ 16 MHz
    IFS3bits.MI2C2IF = 0;
    I2C2CONbits.I2CEN = 1;     // enable I2C

    delay_ms(40);

    lcd_cmd(0b00111000); // function set
    lcd_cmd(0b00111001); // function set, advance instruction mode
    lcd_cmd(0b00010100); // interval osc
    lcd_cmd(0b01110000); // contrast Low
    lcd_cmd(0b01010110);
    lcd_cmd(0b01101100); // follower control

    delay_ms(200);

    lcd_cmd(0b00111000); // set function
    lcd_cmd(0b00001100); // Display On
    lcd_cmd(0b00000001); // Clear Display

    delay_ms(1);
}

void lcd_setCursor(char x, char y) // Set cursor position
{
    int addr = (0x40 * y) + x;
    lcd_cmd(0x80 | addr);
}

void lcd_printChar(char package) // Print character to LCD
{
    // START
    I2C2CONbits.SEN = 1;
    while (I2C2CONbits.SEN == 1);
    IFS3bits.MI2C2IF = 0;

    // Address + Write
    I2C2TRN = 0b01111100;
    while (IFS3bits.MI2C2IF == 0);

    // Control byte (RS=1, last byte)
    IFS3bits.MI2C2IF = 0;
    I2C2TRN = 0b01000000;
    while (IFS3bits.MI2C2IF == 0);

    // Data
    IFS3bits.MI2C2IF = 0;
    I2C2TRN = package;
    while (IFS3bits.MI2C2IF == 0);

    // STOP
    IFS3bits.MI2C2IF = 0;
    I2C2CONbits.PEN = 1;
    while (I2C2CONbits.PEN == 1);
    IFS3bits.MI2C2IF = 0;
}

void lcd_printStr(const char s[]) // Print string to LCD
{
    unsigned int i = 0;

    // START
    I2C2CONbits.SEN = 1;
    while (I2C2CONbits.SEN == 1);
    IFS3bits.MI2C2IF = 0;

    // Address + Write
    I2C2TRN = 0b01111100;
    while (IFS3bits.MI2C2IF == 0);
    IFS3bits.MI2C2IF = 0;

    while (s[i] != '\0') {
        if (s[i + 1] != '\0') {
            // Control byte: RS=1, CONT=1 (more bytes follow)
            I2C2TRN = 0b11000000;
            while (IFS3bits.MI2C2IF == 0);
            IFS3bits.MI2C2IF = 0;

            I2C2TRN = s[i];
            while (IFS3bits.MI2C2IF == 0);
            IFS3bits.MI2C2IF = 0;
        } else {
            // Control byte: RS=1, CONT=0 (last byte)
            I2C2TRN = 0b01000000;
            while (IFS3bits.MI2C2IF == 0);
            IFS3bits.MI2C2IF = 0;

            I2C2TRN = s[i];
            while (IFS3bits.MI2C2IF == 0);
            IFS3bits.MI2C2IF = 0;
        }
        i++;
    }

    // STOP
    IFS3bits.MI2C2IF = 0;
    I2C2CONbits.PEN = 1;
    while (I2C2CONbits.PEN == 1);
    IFS3bits.MI2C2IF = 0;
}
