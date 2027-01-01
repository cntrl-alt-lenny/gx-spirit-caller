#include "game/dma.h"
#include "game/hw_registers.h"
#include <nitro/os_irq.h>

/* Sets the three registers of a DMA channel with interrupts off. */
void MIi_DmaSetParams(int channel, int source, int destination, int control) {
    int previousMask = OS_DisableIrq();
    volatile int *registers = (volatile int *)(REG_ADDR_DMA0SAD + channel * 12);

    registers[0] = source;
    registers[1] = destination;
    registers[2] = control;
    OS_RestoreIrq(previousMask);
}
