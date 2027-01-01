#include "game/hw_registers.h"

typedef unsigned int u32;
extern void MIi_CheckDma0SourceAddress(u32 dmaNo, u32 src, u32 size, u32 dir);
extern void MIi_DmaSetParams_wait(u32 dmaNo, u32 src, u32 dest, u32 ctrl);

void MI_DmaCopy16(u32 dmaNo, u32 src, u32 dest, u32 size) {
    u32 *cnt;

    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(dmaNo, src, size, 0);
    cnt = (u32 *)REG_ADDR_DMA0SAD + (dmaNo * 3 + 2);
    while (*(volatile u32 *)cnt & 0x80000000) {
    }
    MIi_DmaSetParams_wait(dmaNo, src, dest, (size >> 1) | 0x80000000);
    while (*(volatile u32 *)cnt & 0x80000000) {
    }
}
