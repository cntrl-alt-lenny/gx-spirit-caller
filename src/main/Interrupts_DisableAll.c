/* Disable the master switch before masking interrupts on the processor. */
#include "game/hw_registers.h"
#include "game/irq_control.h"
#include <nitro/os_irq.h>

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
