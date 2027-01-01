#include "game/dma.h"
#include "game/hw_registers.h"
#include <nitro/os_irq.h>

typedef unsigned int u32;

void MI_DmaFill32(u32 dmaNo, void *src, u32 value, u32 size) {
    u32 *cnt;
    int irq;

    if (size == 0) {
        return;
    }
    cnt = (u32 *)REG_ADDR_DMA0SAD + (dmaNo * 3 + 2);
    while (*(volatile u32 *)cnt & 0x80000000) {
    }
    irq = OS_DisableIrq();
    *(volatile u32 *)DMA_FILL_ADDRESS(dmaNo) = value;
    MIi_DmaSetParams_wait_noInt(dmaNo, DMA_FILL_ADDRESS(dmaNo), src, (size >> 2) | 0x85000000);
    OS_RestoreIrq(irq);
    while (*(volatile u32 *)cnt & 0x80000000) {
    }
}
