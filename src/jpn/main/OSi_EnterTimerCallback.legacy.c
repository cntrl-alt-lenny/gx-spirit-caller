/* set the callback for a timer interrupt and switch that interrupt on. It stays on. `timer` is
 * the SDK's u32, an unsigned long: with int or unsigned int the "+ 4" is not folded into the
 * address. */
#include "../game/irq_callback.h"
#include <nitro/os_irq.h>

void OSi_EnterTimerCallback(unsigned long timer, IrqCallback callback, void *arg) {
    unsigned int mask = 1 << (timer + 3);

    gOsiDmaTimerCallbacks[timer + 4].callback = callback;
    gOsiDmaTimerCallbacks[timer + 4].arg = arg;
    OS_EnableIrqMask(mask);
    gOsiDmaTimerCallbacks[timer + 4].enabled = 1;
}
