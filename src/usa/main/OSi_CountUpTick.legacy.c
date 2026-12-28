#include "../game/irq_callback.h"

/* Tick count shared between this timer interrupt handler and normal code. */
extern volatile unsigned long long gOsTickOverflows;
extern int gOsTickResetPending;

void OSi_CountUpTick(void *unused) {
    gOsTickOverflows++;
    if (gOsTickResetPending) {
        *(volatile unsigned short *)0x04000102 = 0;
        *(volatile unsigned short *)0x04000100 = 0;
        *(volatile unsigned short *)0x04000102 = 0xc1;
        gOsTickResetPending = 0;
    }
    OSi_EnterTimerCallback(0, OSi_CountUpTick, 0);
}
