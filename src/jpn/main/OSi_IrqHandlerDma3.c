#include "../game/irq_control.h"
#include <nitro/os_irq.h>

void OSi_IrqHandlerDma3(void) {
    OSi_PostIrqEvent(3);
}
