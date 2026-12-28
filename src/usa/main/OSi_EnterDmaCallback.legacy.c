/* set the callback for a DMA interrupt and switch that interrupt on. After the callback it
 * goes back to what it was before this call. */
#include "../game/irq_callback.h"
#include <nitro/os_irq.h>

void OSi_EnterDmaCallback(int channel, IrqCallback callback, void *arg) {
    unsigned int mask = 1 << (channel + 8);

    gOsiDmaTimerCallbacks[channel].callback = callback;
    gOsiDmaTimerCallbacks[channel].arg = arg;
    gOsiDmaTimerCallbacks[channel].enabled = OS_EnableIrqMask(mask) & mask;
}
