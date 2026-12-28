#include "../game/dma.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>

extern IrqCallback OS_GetIrqFunction(unsigned int mask);
extern void MIi_FIFOCallback(void);

/* Sends commands to the 3D engine in parts: MIi_FIFOCallback sends one each time the engine's queue
 * is less than half full. callback gets arg at the end. */
void MI_SendGXCommandAsync(int channel, void *src, int size, IrqCallback callback, void *arg) {
    int irq;

    if (size == 0) {
        if (callback == 0) {
            return;
        }
        callback(arg);
        return;
    }
    while (((volatile GxCommandState *)&gMiGxCommandState)->busy != 0) {
    }
    while (!(((REG_GXSTAT & 0x7000000) >> 24) & (GXSTAT_FIFO_UNDER_HALF >> 24))) {
    }

    gMiGxCommandState.callback = callback;
    gMiGxCommandState.busy = 1;
    gMiGxCommandState.channel = channel;
    gMiGxCommandState.source = (int)src;
    gMiGxCommandState.remaining = size;
    gMiGxCommandState.arg = arg;
    MIi_CheckDma0SourceAddress(channel, (unsigned long)src, size, DMA_SOURCE_UP);
    MI_WaitDma(channel);
    irq = OS_DisableIrq();
    gMiGxCommandState.savedIrqMode = (REG_GXSTAT & GXSTAT_IRQ_MASK) >> 30;
    gMiGxCommandState.savedHandler = OS_GetIrqFunction(IRQ_GX_FIFO);
    REG_GXSTAT = (REG_GXSTAT & ~GXSTAT_IRQ_MASK) | GXSTAT_IRQ_UNDER_HALF;
    OS_SetIrqFunction(IRQ_GX_FIFO, MIi_FIFOCallback);
    OS_EnableIrqMask(IRQ_GX_FIFO);
    MIi_FIFOCallback();
    OS_RestoreIrq(irq);
}
