#include "game/hw_registers.h"

/* Sets the three registers of a DMA channel; the caller looks after the interrupts. */
void MIi_DmaSetParams_noInt(int channel, int source, int destination, int control) {
    volatile int *registers = (volatile int *)(REG_ADDR_DMA0SAD + channel * 12);

    registers[0] = source;
    registers[1] = destination;
    registers[2] = control;
}
