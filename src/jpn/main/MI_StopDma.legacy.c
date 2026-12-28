#include "../game/dma.h"
#include <nitro/os_irq.h>

/* Three words for each channel: source, destination, control. */
#define DMA_REGISTERS 0x040000b0

void MI_StopDma(int channel) {
    int irq = OS_DisableIrq();
    /* the upper half of the control word */
    volatile unsigned short *control = (volatile unsigned short *)(DMA_REGISTERS + (channel * 6 + 5) * 2);

    *control &= ~((DMA_START_MASK | DMA_REPEAT) >> 16);
    *control &= ~(DMA_ENABLE >> 16);
    *control;
    *control;
    if (!channel) {
        /* channel 0 also copies one halfword from address 0 to address 0 */
        unsigned int *registers = (unsigned int *)DMA_REGISTERS;

        *(volatile unsigned int *)(DMA_REGISTERS + channel * 12) = 0;
        *(volatile unsigned int *)((char *)registers + channel * 12 + 4) = 0;
        *(volatile unsigned int *)((char *)registers + channel * 12 + 8) =
            DMA_ENABLE | DMA_SOURCE_FIXED | DMA_DEST_FIXED | 1;
    }
    OS_RestoreIrq(irq);
}
