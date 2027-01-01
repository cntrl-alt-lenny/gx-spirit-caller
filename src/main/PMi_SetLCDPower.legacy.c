#include "game/hw_registers.h"
#include "game/power_state.h"
#include "game/power.h"
#include "game/shared_work.h"

#define LCD_OFF_FRAMES 7 /* switching on is refused until more frames have passed */

/* Switches both screens on (`mode` 1) or off (0), and the power light to `led` unless that is 0.
 * `wait`: wait until the light is done. Returns 0 if it is too early to switch them on again and
 * `force` is 0, else 1. */
int PMi_SetLCDPower(int mode, int led, int force, int wait) {
    if (mode != 0) {
        if (mode == 1) {
            if (force == 0 && (unsigned int)(FRAME_COUNT - gPmLcdOffFrame) <= LCD_OFF_FRAMES) {
                return 0;
            }
            if (led != 0) {
                if (wait != 0) {
                    Pm_SetLed(led);
                } else {
                    PMi_SetLEDAsync(led, 0, 0);
                }
            }
            REG_POWCNT1 |= 1;
        }
    } else {
        REG_POWCNT1 &= ~1;
        gPmLcdOffFrame = FRAME_COUNT;
        if (led != 0) {
            if (wait != 0) {
                Pm_SetLed(led);
            } else {
                PMi_SetLEDAsync(led, 0, 0);
            }
        }
    }
    return 1;
}
