#include "game/hw_registers.h"

extern void MIi_CheckAnotherAutoDMA(int channel, unsigned int mode);
extern void MIi_CheckDma0SourceAddress(unsigned int dmaNo, unsigned int src, unsigned int size,
    unsigned int dir);
extern void MIi_DmaSetParams(int ch, int sad, int dad, int ctrl);

void MIi_CardDmaCopy32(unsigned int dmaNo, unsigned int src, unsigned int dest, unsigned int size) {
    unsigned int *cnt;

    MIi_CheckAnotherAutoDMA(dmaNo, -1);
    MIi_CheckDma0SourceAddress(dmaNo, src, size, 0x1000000);
    if (size == 0) {
        return;
    }
    cnt = (unsigned int *)REG_ADDR_DMA0SAD + (dmaNo * 3 + 2);
    while (*(volatile unsigned int *)cnt & 0x80000000) {
    }
    MIi_DmaSetParams(dmaNo, src, dest, 0xaf000001);
}
