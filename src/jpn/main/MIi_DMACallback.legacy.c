#include "../game/dma.h"
#include <nitro/os_irq.h>

/* The interrupt after the last part of MI_SendGXCommandAsync: turns the FIFO interrupt off, puts
 * back its mode and handler, then calls the caller's function. */
void MIi_DMACallback(void *unused) {
    IrqCallback callback;
    void *arg;

    OS_DisableIrqMask(IRQ_GX_FIFO);
    REG_GXSTAT = (gMiGxCommandState.savedIrqMode << 30) | (REG_GXSTAT & ~GXSTAT_IRQ_MASK);
    OS_SetIrqFunction(IRQ_GX_FIFO, gMiGxCommandState.savedHandler);
    gMiGxCommandState.busy = 0;
    callback = gMiGxCommandState.callback;
    arg = gMiGxCommandState.arg;
    if (callback != 0) {
        callback(arg);
    }
}
