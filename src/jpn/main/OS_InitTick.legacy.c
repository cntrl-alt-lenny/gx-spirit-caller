#include "../game/alarm_ops.h"
#include "../game/system_start.h"
#include "../game/tick_count.h"

#include "../game/irq_callback.h"
#include <nitro/os_irq.h>

static inline void setup_timer(volatile unsigned short *control,
                               volatile unsigned short *count) {
    *control = 0;
    *count = 0;
    *control = 0xc1;
}

/* Reserve timer zero once and count its overflows by interrupt. */
void OS_InitTick(void) {
    if (gOSi_IsTickInitialised == 0) {
        gOSi_IsTickInitialised = 1;
        Os_ReserveTimer(0);
        gOsTickOverflows = 0;
        setup_timer((volatile unsigned short *)0x04000102,
                    (volatile unsigned short *)0x04000100);
        OS_SetIrqFunction(8, OSi_CountUpTick);
        OS_EnableIrqMask(8);
        gOsTickResetPending = 0;
    }
}
