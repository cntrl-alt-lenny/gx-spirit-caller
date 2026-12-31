#include "../../game/dma.h"
#include <nitro/os_irq.h>

#define REG_DMA0SAD 0x040000b0 /* source, destination and control; 12 bytes for each channel */

/* Sets the three registers of a DMA channel with interrupts off. */
void MIi_DmaSetParams(int channel, int source, int destination, int control) {
    int previousMask = OS_DisableIrq();
    volatile int *registers = (volatile int *)(REG_DMA0SAD + channel * 12);

    registers[0] = source;
    registers[1] = destination;
    registers[2] = control;
    OS_RestoreIrq(previousMask);
}
