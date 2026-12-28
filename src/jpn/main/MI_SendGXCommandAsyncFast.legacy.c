#include "../game/dma.h"
#include <nitro/mi.h>

extern void MIi_CheckAnotherAutoDMA(int channel, unsigned int mode);
extern void MIi_DMAFastCallback(void *unused);

/* Sends commands to the 3D engine in one copy that the engine itself paces. callback gets arg at
 * the end. */
void MI_SendGXCommandAsyncFast(int channel, void *source, unsigned int size, IrqCallback callback,
    void *arg) {
    if (size == 0) {
        if (callback == 0) {
            return;
        }
        callback(arg);
        return;
    }
    /* MIi_DMAFastCallback clears it from the interrupt */
    while (((volatile GxCommandState *)&gMiGxCommandState)->busy != 0) {
    }
    gMiGxCommandState.busy = 1;
    gMiGxCommandState.channel = channel;
    gMiGxCommandState.callback = callback;
    gMiGxCommandState.arg = arg;
    MIi_CheckAnotherAutoDMA(channel, DMA_START_GX_FIFO);
    MIi_CheckDma0SourceAddress(channel, (unsigned long)source, size, DMA_SOURCE_UP);
    MI_WaitDma(channel);
    OSi_EnterDmaCallback(channel, MIi_DMAFastCallback, 0);
    MIi_DmaSetParams(channel, (int)source, GX_FIFO_ADDRESS,
        (DMA_ENABLE | DMA_IRQ | DMA_START_GX_FIFO | DMA_32BIT | DMA_DEST_FIXED) | (size >> 2));
}
