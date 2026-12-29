/* OS_GetIrqFunction: the callback for the lowest interrupt in `mask`, or 0. */
#include "../game/irq_control.h"
#include "../game/irq_callback.h"

IrqCallback OS_GetIrqFunction(unsigned int mask) {
    int index = 0;
    DtcmIrqHandler *entry = OSi_IrqCallbackTable;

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
    } while (index < IRQ_HANDLER_COUNT);
    return 0;
}
