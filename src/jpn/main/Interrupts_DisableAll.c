/* Disable the master switch before masking interrupts on the processor. */
#include "../game/irq_control.h"
#include <nitro/os_irq.h>

#define REG_IME (*(volatile unsigned short *)0x04000208)
/* Returns the old flag, which the caller here does not use; the original reads it all the same. */
static inline int disableInterruptMaster(void) {
    unsigned short old = REG_IME;

    REG_IME = 0;
    return old;
}

int Interrupts_DisableAll(void) {
    disableInterruptMaster();
    return OS_DisableIrq();
}
