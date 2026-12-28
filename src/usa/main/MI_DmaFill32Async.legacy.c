#include "../game/dma.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>

/* Fills memory in the background: the channel copies its fill word again and again. callback gets
 * arg at the end; without one there is no interrupt. */
void MI_DmaFill32Async(int channel, void *destination, unsigned int value, unsigned int size,
    IrqCallback callback, void *arg) {
    int irq;

    if (!size) {
        if (callback) {
            callback(arg);
        }
        return;
    }
    MI_WaitDma(channel);
    if (callback) {
        OSi_EnterDmaCallback(channel, callback, arg);
        irq = OS_DisableIrq();
        *(volatile unsigned int *)DMA_FILL_ADDRESS(channel) = value;
        MIi_DmaSetParams_noInt(channel, DMA_FILL_ADDRESS(channel), (int)destination,
            (size >> 2) | (DMA_ENABLE | DMA_IRQ | DMA_32BIT | DMA_SOURCE_FIXED));
        OS_RestoreIrq(irq);
    } else {
        irq = OS_DisableIrq();
        *(volatile unsigned int *)DMA_FILL_ADDRESS(channel) = value;
        MIi_DmaSetParams_noInt(channel, DMA_FILL_ADDRESS(channel), (int)destination,
            (size >> 2) | (DMA_ENABLE | DMA_32BIT | DMA_SOURCE_FIXED));
        OS_RestoreIrq(irq);
    }
}
