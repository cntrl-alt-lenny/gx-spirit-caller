#include "game/pxi_callbacks.h"
#include "game/shared_work.h"
#include <nitro/os_irq.h>

/* Sets the function that gets the words of a channel, or none with 0. A bit in the shared memory
 * tells the other processor whether there is one. */
void PXI_SetFifoRecvCallback(int tag, void (*callback)(int, unsigned int, int)) {
    volatile SharedWork *work = SHARED_WORK;
    int irq = OS_DisableIrq();
    gPxiFifoCallbacks[tag] = callback;
    if (callback != 0) {
        work->ready[0] = work->ready[0] | (1U << tag);
    } else {
        work->ready[0] = work->ready[0] & ~(1U << tag);
    }
    OS_RestoreIrq(irq);
}
