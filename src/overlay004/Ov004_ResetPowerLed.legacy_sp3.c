#include "ov004_wifi.h"

#define LED_ON 1

extern int PMi_SendLEDPatternCommand(int pattern);

/* The light is on without blinking. */
int Ov004_ResetPowerLed(void) {
    return PMi_SendLEDPatternCommand(LED_ON);
}
