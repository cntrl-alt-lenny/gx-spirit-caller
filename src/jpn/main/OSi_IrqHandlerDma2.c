#include "../game/irq_control.h"
#include <nitro/os_irq.h>

void OSi_IrqHandlerDma2(void) {
    OSi_PostIrqEvent(2);
}
