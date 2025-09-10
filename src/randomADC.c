#include "xc.h"
#include <stdio.h>
#include "stdlib.h"
#include <p24Fxxxx.h>
#include "../include/randomADC.h"

void __delay_ms(unsigned int ms) {
    while (ms-- > 0) {
        asm("repeat #15998");
        asm("nop");
    }
}

void __delay_us(unsigned int us) {
    while (us-- > 0) {
        asm("repeat #1598");
        asm("nop");
    }
}

#define SAMPLE_DIVIDER 1

void __attribute__((__interrupt__,__auto_psv__)) _T3Interrupt(void) {
    _T3IF = 0;
}

void adc_init() {
    TRISBbits.TRISB3 = 1;  //sets RB3 input
            
    AD1PCFGbits.PCFG3 = 0; //setup I/O analog
    
    AD1CON2bits.VCFG = 0b000; // uses AVDD (3.3V) and AVSS (0V) as max/min
    AD1CON3bits.ADCS = 1; //TAD >= 75ns (Tcy = 62.5ns) = 2*Tcy
    AD1CON1bits.SSRC = 2; //sample on timer 3 events
    AD1CON3bits.SAMC = 1; // 1 auto sample time bit
    AD1CON1bits.FORM = 0b00; // data output form, unsigned 0V = 0b0000000000, 3.3V = 0b1111111111
    
    AD1CON1bits.ASAM = 1; //sampling begins immediately after last sampling completes
    AD1CON2bits.SMPI = 0b0000; //sets ADC interrupt after 1 samples
    AD1CON1bits.ADON = 1; //turn on ADC
    AD1CHSbits.CH0SA = 0b101;
    
    
    _AD1IF = 0; //clear IF
    _AD1IE = 0; //interrupt enable
    
    TMR3 = 0; //setup timer3
    T3CON = 0;
    T3CONbits.TCKPS = 0b11;
    PR3 = (62499/SAMPLE_DIVIDER);
    _T3IF = 0;
    _T3IE = 1;
    T3CONbits.TON = 1;
}

void initRandomSeed(void) {
    AD1CON1bits.ADON = 0; // Turn off ADC module
    AD1CON1bits.FORM = 0; // Data output format: integer
    AD1CON2bits.VCFG = 0; // Voltage reference: AVDD and AVSS
    AD1CON3bits.ADRC = 0; // Clock derived from system clock
    AD1CON3bits.SAMC = 0b11111; // Auto-sample time bits (maximum value)
    AD1CON3bits.ADCS = 0b11111111; // Conversion clock select bits (maximum value)
    //AD1CHS0bits.CH0SA = 6; // Select AN6 as input for MUX A
    AD1CON1bits.SSRC = 0b111; // Auto-conversion
    AD1CON1bits.ADON = 1; // Turn on ADC module
    // Wait for the ADC to stabilize
    __delay_ms(10);
    
    // Perform an initial conversion to discard any noisy values
    AD1CON1bits.SAMP = 1; // Start sampling
    __delay_us(10); // Sampling time
    AD1CON1bits.SAMP = 0; // Stop sampling
    while (!AD1CON1bits.DONE); // Wait for conversion to complete
    uint16_t discardValue = ADC1BUF0; // Read and discard the value
    
    // Now use the ADC reading as the seed for the random number generator
    srand(ADC1BUF0);
}