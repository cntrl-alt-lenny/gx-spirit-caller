#include "game/dma.h"
#include "game/hw_registers.h"
#include <nitro/os_irq.h>

void MI_StopDma(int channel) {
    int irq = OS_DisableIrq();
    /* the upper half of the control word */
    volatile unsigned short *control =
        (volatile unsigned short *)(REG_ADDR_DMA0SAD + (channel * 6 + 5) * 2);

    *control &= ~((DMA_START_MASK | DMA_REPEAT) >> 16);
    *control &= ~(DMA_ENABLE >> 16);
    *control;
    *control;
    if (!channel) {
        /* channel 0 also copies one halfword from address 0 to address 0 */
        volatile unsigned int *registers =
            (volatile unsigned int *)(REG_ADDR_DMA0SAD + channel * 12);

        registers[0] = 0;
        registers[1] = 0;
        registers[2] = DMA_ENABLE | DMA_SOURCE_FIXED | DMA_DEST_FIXED | 1;
    }
    OS_RestoreIrq(irq);
}
