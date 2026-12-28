#include "ov004_wifi.h"

#define SETTINGS_LED_PATTERN 15

/* Returns zero after reading the light pattern. */
extern int Pm_ReadLedPattern(int *value);
extern int PMi_SendLEDPatternCommand(int pattern);

/* Selects pattern 15 unless it is already active. */
void Ov004_UpdatePowerLed(void) {
    int pattern;

    if (Pm_ReadLedPattern(&pattern) != 0) {
        return;
    }
    if (pattern == SETTINGS_LED_PATTERN) {
        return;
    }
    PMi_SendLEDPatternCommand(SETTINGS_LED_PATTERN);
}
