#include "xc.h"
#include "../include/led.h"

void led_setup() // Initialize LED settings
{
    LATAbits.LATA0 = 1;
    TRISAbits.TRISA0 = 0;
}
