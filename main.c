
//Name: Sam Chea
//Student ID number: 5791329
//Course number: EE2361
//Term: Spring 2024
//Lab/assignment number: Final Project
//Short Program Description: 


#include "xc.h"
#include <p24Fxxxx.h>
#include "include/lcd.h"
#include "include/random_num_generator.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "include/main_functions.h"
#include "include/keypad.h"
#include "include/randomADC.h"

// CW1: FLASH CONFIGURATION WORD 1 (see PIC24 Family Reference Manual 24.1)
#pragma config ICS = PGx1          // Comm Channel Select (Emulator EMUC1/EMUD1 pins are shared with PGC1/PGD1)
#pragma config FWDTEN = OFF        // Watchdog Timer Enable (Watchdog Timer is disabled)
#pragma config GWRP = OFF          // General Code Segment Write Protect (Writes to program memory are allowed)
#pragma config GCP = OFF           // General Code Segment Code Protect (Code protection is disabled)
#pragma config JTAGEN = OFF        // JTAG Port Enable (JTAG port is disabled)


// CW2: FLASH CONFIGURATION WORD 2 (see PIC24 Family Reference Manual 24.1)
#pragma config I2C1SEL = PRI       // I2C1 Pin Location Select (Use default SCL1/SDA1 pins)
#pragma config IOL1WAY = OFF       // IOLOCK Protection (IOLOCK may be changed via unlocking seq)
#pragma config OSCIOFNC = ON       // Primary Oscillator I/O Function (CLKO/RC15 functions as I/O pin)
#pragma config FCKSM = CSECME      // Clock Switching and Monitor (Clock switching is enabled, 
                                       // Fail-Safe Clock Monitor is enabled)
#pragma config FNOSC = FRCPLL      // Oscillator Select (Fast RC Oscillator with PLL module (FRCPLL))

int COLOR_IND[10];
char COLOR[10][10] = {"RED",
                        "GREEN", 
                        "BLUE",
                        "PURPLE",
                        "YELLOW",
                        "CYAN",
                        "PINK",
                        "ORANGE",
                        "TURQUOISE",
                        "WHITE"};

int r[10] = {255, 0, 0, 255, 255, 0, 255, 255, 50, 255};
int g[10] = {0, 255, 0, 0, 255, 255, 30, 50, 205, 255};
int b[10] = {0, 0, 255, 255, 0, 255, 25, 0, 70, 255};


void setup(void) { // General setup function
    CLKDIVbits.RCDIV = 0;  //Set RCDIV=1:1 (default 2:1) 32MHz or FCY/2=16M
    AD1PCFG |= 0x9fff; // setup digital I/O
    srand(readKeypadRAW());
    //srand(0x100);
}

void delay_us(unsigned int us) { // Microsecond delay
    while (us-- > 0) {
        asm("repeat #1598");
        asm("nop");
    }
}
    
void assign_color() // Assign random colors to COLOR_IND array
{
    int i;
    
    for (i = 0; i < 10; i++) {
        COLOR_IND[i] = gen_num();
    }
}

void loop() { // Loop through colors and display on LCD
    int c;
   
    lcd_setCursor(0, 0); //top line
    
    writeColor(255, 0 , 0); //red
    lcd_cmd(0b1); //clear
    lcd_setCursor(0, 0); //top line
    c = 48 + COLOR_IND[0];
    delay_us(10);
    lcd_printChar(c);
    lcd_setCursor(0, 1); //bottom line
    lcd_printStr("RED");
    delay_ms(1000);
    
    writeColor(0, 255, 0); //green
    lcd_cmd(0b1); //clear
    lcd_setCursor(0, 0); //top line
    c = 48 + COLOR_IND[1];
    delay_us(10);
    lcd_printChar(c);
    lcd_setCursor(0, 1); //bottom line
    lcd_printStr("GREEN");
    delay_ms(1000);
    
    writeColor(0, 0, 255); //blue
    lcd_cmd(0b1); //clear
    lcd_setCursor(0, 0); //top line
    c = 48 + COLOR_IND[2];
    delay_us(10);
    lcd_printChar(c);
    lcd_setCursor(0, 1); //bottom line
    lcd_printStr("BLUE");
    delay_ms(1000);
    
    writeColor(255, 0, 255); //purple
    lcd_cmd(0b1); //clear
    lcd_setCursor(0, 0); //top line
    c = 48 + COLOR_IND[3];
    delay_us(10);
    lcd_printChar(c);
    lcd_setCursor(0, 1); //bottom line
    lcd_printStr("PURPLE");
    delay_ms(1000);
    
    writeColor(255, 255, 0); //yellow
    lcd_cmd(0b1); //clear
    lcd_setCursor(0, 0); //top line
    c = 48 + COLOR_IND[4];
    delay_us(10);
    lcd_printChar(c);
    lcd_setCursor(0, 1); //bottom line
    lcd_printStr("YELLOW");
    delay_ms(1000);
    
    writeColor(0, 255, 255); //cyan
    lcd_cmd(0b1); //clear
    lcd_setCursor(0, 0); //top line
    c = 48 + COLOR_IND[5];
    delay_us(10);
    lcd_printChar(c);
    lcd_setCursor(0, 1); //bottom line
    lcd_printStr("CYAN");
    delay_ms(1000);
    
    writeColor(255, 30, 25); //pink
    lcd_cmd(0b1); //clear
    lcd_setCursor(0, 0); //top line
    c = 48 + COLOR_IND[6];
    delay_us(10);
    lcd_printChar(c);
    lcd_setCursor(0, 1); //bottom line
    lcd_printStr("PINK");
    delay_ms(1000);
    
    writeColor(255, 50, 0); //orange
    lcd_cmd(0b1); //clear
    lcd_setCursor(0, 0); //top line
    c = 48 + COLOR_IND[7];
    delay_us(10);
    lcd_printChar(c);
    lcd_setCursor(0, 1); //bottom line
    lcd_printStr("ORANGE");
    delay_ms(1000);
    
    writeColor(50,205,70); //turquoise
    lcd_cmd(0b1); //clear
    lcd_setCursor(0, 0); //top line
    c = 48 + COLOR_IND[8];
    delay_us(10);
    lcd_printChar(c);
    lcd_setCursor(0, 1); //bottom line
    lcd_printStr("TURQUOISE");
    delay_ms(1000);
    
    writeColor(255, 255, 255); //white
    lcd_cmd(0b1); //clear
    lcd_setCursor(0, 0); //top line
    c = 48 + COLOR_IND[9];
    delay_us(10);
    lcd_printChar(c);
    lcd_setCursor(0, 1); //bottom line
    lcd_printStr("WHITE");
    delay_ms(1000);
}
    
int main(void) { // Main function
    
    setup();
    led_setup();
    lcd_init();
    adc_init();
    srand(ADC1BUF5);
    initRandomSeed();
    reset_rand();
    assign_color();
    initKeypad();
    
    loop();
    
    reset_rand();
    int ans_ind = gen_num();
    int correct_num = COLOR_IND[ans_ind];
    int got_ans = 0;
    char guessed_ans = '_';
    
    lcd_cmd(0b1); //clear
    lcd_setCursor(0, 0); //top line
    lcd_printStr("What number was ");
    lcd_printStr(COLOR[ans_ind]);
    writeColor(r[ans_ind], g[ans_ind], b[ans_ind]);
    for (int i = 0; i < 16; i++) {
        lcd_cmd(0x18); //left shift
        delay_us(27);
        
        delay_ms(100);
    } 
    
     while(got_ans != 1)
    {
        guessed_ans = readKeypadRAW();
        if (guessed_ans != '_') 
        {
            got_ans = 1;
        }
    }
    
    lcd_cmd(0b00000001); 
    lcd_setCursor(8,0);
    
     if (guessed_ans == (48 + correct_num)) 
     {
        lcd_printStr("YOU WIN! HAVE A COOKIE!");
        delay_ms(500);
     } 
     else 
     {
        lcd_printStr("SUCKER!");
        delay_ms(500);
     }
    for (int i = 0; i < 160; i++) {
        lcd_cmd(0x18); //left shift
        delay_us(27);
        
        delay_ms(100);
    }
     
    while(1){
        int x = 0;
    }
}