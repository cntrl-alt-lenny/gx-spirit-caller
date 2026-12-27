#include <nitro/os_irq.h>

void OSi_IrqHandlerDma0(void) {
    OSi_PostIrqEvent(0);
}
