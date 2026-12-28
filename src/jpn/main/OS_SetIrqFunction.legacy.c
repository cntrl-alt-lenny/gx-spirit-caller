/* OS_SetIrqFunction: set the callback for every interrupt in `mask`. */
#include "../game/irq_callback.h"

extern IrqCallback OSi_IrqCallbackTable[];

void OS_SetIrqFunction(unsigned int mask, IrqCallback callback) {
    int index;

    for (index = 0; index < 22; index++, mask >>= 1) {
        if (mask & 1) {
            IrqCallbackInfo *entry = 0;

            if (index >= 8 && index <= 11) {
                entry = &gOsiDmaTimerCallbacks[index - 8];
            } else if (index >= 3 && index <= 6) {
                entry = &gOsiDmaTimerCallbacks[index + 1];
            } else {
                OSi_IrqCallbackTable[index] = callback;
            }
            if (entry) {
                entry->callback = callback;
                entry->arg = 0;
                entry->enabled = 1;
            }
        }
    }
}
