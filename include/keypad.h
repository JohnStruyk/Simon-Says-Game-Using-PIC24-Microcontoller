#ifndef KEYPAD_H
#define	KEYPAD_H

#ifdef	__cplusplus
extern "C" {
#endif
void initKeypad(void); // Initialize keypad I/O and settings
char readKeypadRAW(void); // Read a key from the keypad (raw, no debouncing)
#ifdef	__cplusplus
}
#endif

#endif	/* KEYPAD_H */

