#include "../game/cartridge_slot.h"

extern int gCtrdgPulledOut;
extern int (*gCtrdgPulledOutCallback)(int);
extern void OS_HaltForever(void);

void CTRDGi_PulledOutCallback(int unused, int value) {
    int r;

    if ((value & 0x3f) == 0x11) {
        if (gCtrdgPulledOut) {
            return;
        }
        r = 0;
        if (gCtrdgPulledOutCallback) {
            r = gCtrdgPulledOutCallback(0);
        }
        if (r) {
            CTRDG_TerminateForPulledOut();
        }
        gCtrdgPulledOut = 1;
        return;
    }
    OS_HaltForever();
}
