#include "../../game/dma.h"
#include <nitro/os_irq.h>

#define REG_BASE 0x04000000
#define REG_DMA0SAD 0x040000b0 /* source, destination and control; 12 bytes for each channel */

/* Sets the three registers of a DMA channel with interrupts off. */
void MIi_DmaSetParams(int channel, int source, int destination, int control) {
    int previousMask = OS_DisableIrq();

    /* The source is addressed from the register base and the other two from the first channel:
     * written one way for all three, the bytes differ. */
    *(volatile int *)(REG_BASE + channel * 12 + 0xb0) = source;
    {
        volatile int *first = (volatile int *)REG_DMA0SAD;

        *(volatile int *)((char *)first + channel * 12 + 4) = destination;
        *(volatile int *)((char *)first + channel * 12 + 8) = control;
    }
    OS_RestoreIrq(previousMask);
}
