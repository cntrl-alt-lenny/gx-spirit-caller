#include "../game/power.h"
#include "ov004_wifi.h"

#define LED_ON 1

/* The light is on without blinking. */
int Ov004_ResetPowerLed(void) {
    return PMi_SendLEDPatternCommand(LED_ON);
}
