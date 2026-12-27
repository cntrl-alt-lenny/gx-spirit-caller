#include <nitro/os_irq.h>

void OSi_IrqHandlerTimer0(void) {
    OSi_PostIrqEvent(4);
}
