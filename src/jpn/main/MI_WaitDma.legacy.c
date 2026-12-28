#include "../game/dma.h"
#include <nitro/os_irq.h>

/* Three words for each channel: source, destination, control. */
#define DMA_REGISTERS 0x040000b0

/* Waits until the channel has ended its copy. */
void MI_WaitDma(int channel) {
    int irq = OS_DisableIrq();
    volatile unsigned int *control = (volatile unsigned int *)DMA_REGISTERS + (channel * 3 + 2);

    while (*control & DMA_ENABLE) {
    }
    if (channel == 0) {
        /* channel 0 also copies one halfword from address 0 to address 0 */
        volatile unsigned int *registers = (volatile unsigned int *)DMA_REGISTERS;

        *(volatile unsigned int *)(0x04000000 + channel * 12 + 0xb0) = 0;
        *(volatile unsigned int *)((char *)registers + channel * 12 + 4) = 0;
        *(volatile unsigned int *)((char *)registers + channel * 12 + 8) =
            DMA_ENABLE | DMA_SOURCE_FIXED | DMA_DEST_FIXED | 1;
    }
    OS_RestoreIrq(irq);
}
