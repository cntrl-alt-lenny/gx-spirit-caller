#include "../game/power.h"

extern int gPmLcdOffFrame;
extern int Pm_SetLed(int a);
extern int PMi_SetLEDAsync(int mode, PowerCallback callback, int *c);

int PMi_SetLCDPower(int mode, int a, int skip, int flag) {
    if (mode != 0) {
        if (mode == 1) {
            if (skip == 0 && (unsigned int)(*(int *)0x027ffc3c - gPmLcdOffFrame) <= 7) {
                return 0;
            }
            if (a != 0) {
                if (flag != 0) {
                    Pm_SetLed(a);
                } else {
                    PMi_SetLEDAsync(a, 0, 0);
                }
            }
            *(unsigned short *)0x04000304 |= 1;
        }
    } else {
        *(unsigned short *)0x04000304 &= ~1;
        gPmLcdOffFrame = *(int *)0x027ffc3c;
        if (a != 0) {
            if (flag != 0) {
                Pm_SetLed(a);
            } else {
                PMi_SetLEDAsync(a, 0, 0);
            }
        }
    }
    return 1;
}
