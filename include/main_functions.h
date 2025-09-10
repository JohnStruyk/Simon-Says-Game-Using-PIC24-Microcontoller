#ifndef MAIN_FUNCTIONS_H
#define	MAIN_FUNCTIONS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Assembly functions */
void write_0(void); // Send a '0' bit to the LED strip
void write_1(void); // Send a '1' bit to the LED strip
void bsv_wait_100us(void); // Wait for approximately 100 microseconds
void bsv_wait_1ms(void); // Wait for approximately 1 millisecond

/* C functions */
void led_setup(void); // Initialize LED settings
void delay(unsigned int ms); // Millisecond delay
void writeColor(int r, int g, int b); // Send RGB color to LED strip

#ifdef __cplusplus
}
#endif

#endif    /* MAIN_FUNCTIONS_H */