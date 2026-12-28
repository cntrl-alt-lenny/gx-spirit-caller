#include "../game/dma.h"
#include <nitro/mi.h>
#include <nitro/mi_dma.h>

/* Without a callback the copy ends without an interrupt. */
void MI_DmaCopy32Async(int channel, const void *src, void *dst, unsigned int size,
    IrqCallback callback, void *arg) {
    MIi_CheckDma0SourceAddress(channel, (unsigned long)src, size, DMA_SOURCE_UP);
    if (size == 0) {
        if (callback == 0) {
            return;
        }
        callback(arg);
        return;
    }
    MI_WaitDma(channel);
    if (callback != 0) {
        OSi_EnterDmaCallback(channel, callback, arg);
        MIi_DmaSetParams(channel, (int)src, (int)dst,
            (size >> 2) | (DMA_ENABLE | DMA_IRQ | DMA_32BIT));
        return;
    }
    MIi_DmaSetParams(channel, (int)src, (int)dst, (size >> 2) | (DMA_ENABLE | DMA_32BIT));
}
