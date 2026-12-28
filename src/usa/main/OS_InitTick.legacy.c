#include "../game/irq_callback.h"
#include <nitro/os_irq.h>

extern unsigned short gOSi_IsTickInitialised;
extern unsigned int gOsTickResetPending;
extern unsigned int gOsTickOverflows[2];
extern void Os_ReserveTimer(int bit);
extern void OSi_CountUpTick(void *);

static inline void setup_timer(volatile unsigned short *control,
                               volatile unsigned short *count) {
    *control = 0;
    *count = 0;
    *control = 0xc1;
}

void OS_InitTick(void) {
    unsigned int counter;
    if (gOSi_IsTickInitialised == 0) {
    gOSi_IsTickInitialised = 1;
    Os_ReserveTimer(0);
    counter = (unsigned int)gOsTickOverflows;
    *(unsigned int *)counter = 0;
    *(unsigned int *)(counter + 4) = 0;
    setup_timer((volatile unsigned short *)0x04000102,
                (volatile unsigned short *)0x04000100);
    OS_SetIrqFunction(8, OSi_CountUpTick);
    OS_EnableIrqMask(8);
    gOsTickResetPending = 0;
    }
}
