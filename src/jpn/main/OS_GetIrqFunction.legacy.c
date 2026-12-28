/* OS_GetIrqFunction: the callback for the lowest interrupt in `mask`, or 0. */
#include "../game/irq_callback.h"

extern IrqCallback OSi_IrqCallbackTable[];

IrqCallback OS_GetIrqFunction(unsigned int mask) {
    int index = 0;
    IrqCallback *entry = OSi_IrqCallbackTable;

    do {
        if (mask & 1) {
            if (index >= 8 && index <= 11) {
                return gOsiDmaTimerCallbacks[index - 8].callback;
            }
            if (index >= 3 && index <= 6) {
                return gOsiDmaTimerCallbacks[index + 1].callback;
            }
            return *entry;
        }
        index++;
        mask >>= 1;
        entry++;
    } while (index < 22);
    return 0;
}
