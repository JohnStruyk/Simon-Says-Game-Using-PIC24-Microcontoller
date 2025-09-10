#ifndef LCD_H
#define LCD_H

#ifdef __cplusplus
extern "C" {
#endif

void pic24_init(void); // Initialize PIC24 settings (clock, pins)
void delay_ms(unsigned int ms); // Millisecond delay
void lcd_cmd(char package); // Send command to LCD
void lcd_init(void); // Initialize LCD
void lcd_setCursor(char x, char y); // Set cursor position
void lcd_printChar(char package); // Print character to LCD
void lcd_printStr(const char s[]); // Print string to LCD

#ifdef __cplusplus
}
#endif

#endif /* LCD_H */
