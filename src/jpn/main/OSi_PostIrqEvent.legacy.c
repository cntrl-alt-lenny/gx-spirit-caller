#include "../game/irq_callback.h"
#include <nitro/os_irq.h>

extern unsigned short gOsiDmaTimerIrqBits[]; /* the bit of each slot's interrupt */

/* The interrupt of a DMA channel (slot 0 to 3) or a timer (4 to 7): calls its callback once and
 * records the interrupt. Unless the slot says otherwise, the interrupt is switched off. */
void OSi_PostIrqEvent(int slot) {
    int mask = 1 << gOsiDmaTimerIrqBits[slot];
    IrqCallback callback = gOsiDmaTimerCallbacks[slot].callback;

    gOsiDmaTimerCallbacks[slot].callback = 0;
    if (callback != 0) {
        callback(gOsiDmaTimerCallbacks[slot].arg);
    }
    IRQ_CHECK_FLAGS |= mask;
    if (gOsiDmaTimerCallbacks[slot].enabled != 0) {
        return;
    }
    OS_DisableIrqMask(mask);
}
