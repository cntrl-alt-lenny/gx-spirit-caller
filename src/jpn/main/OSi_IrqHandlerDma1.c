#include "../game/irq_control.h"
#include <nitro/os_irq.h>

void OSi_IrqHandlerDma1(void) {
    OSi_PostIrqEvent(1);
}
