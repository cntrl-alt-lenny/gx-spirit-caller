#include "../game/dma.h"
#include <nitro/os_irq.h>

/* Three words for each channel: source, destination, control. */
#define DMA_REGISTERS 0x040000b0

void MI_StopDma(int channel) {
    int irq = OS_DisableIrq();
    /* the upper half of the control word */
    unsigned short *control = (unsigned short *)(0x04000000 + (channel * 6 + 5) * 2 + 0xb0);

    *(volatile unsigned short *)control &= ~((DMA_START_MASK | DMA_REPEAT) >> 16);
    *(volatile unsigned short *)control &= ~(DMA_ENABLE >> 16);
    *(volatile unsigned short *)control;
    *(volatile unsigned short *)control;
    if (!channel) {
        /* channel 0 also copies one halfword from address 0 to address 0 */
        unsigned int *registers = (unsigned int *)DMA_REGISTERS;

        *(volatile unsigned int *)(0x04000000 + channel * 12 + 0xb0) = 0;
        *(volatile unsigned int *)((char *)registers + channel * 12 + 4) = 0;
        *(volatile unsigned int *)((char *)registers + channel * 12 + 8) =
            DMA_ENABLE | DMA_SOURCE_FIXED | DMA_DEST_FIXED | 1;
    }
    OS_RestoreIrq(irq);
}
