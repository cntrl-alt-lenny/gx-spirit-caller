#include "../game/irq_control.h"
#include <nitro/os_irq.h>

void OSi_IrqHandlerTimer1(void) {
    OSi_PostIrqEvent(5);
}
