/* Program one DMA channel, wait two reads of the DMA registers, and leave channel 0 in its
 * reset state (MIi_DmaSetParams_wait without the interrupt lock). */
#include "game/dma.h"
#include "game/hw_registers.h"

typedef unsigned int u32;

void MIi_DmaSetParams_wait_noInt(u32 dmaNo, u32 src, void *dest, u32 ctrl) {
    struct Channel { u32 source; void *destination; u32 control; };
    volatile struct Channel *p = (volatile struct Channel *)(dmaNo * 12 + REG_ADDR_DMA0SAD);

    p->source = src;
    p->destination = dest;
    p->control = ctrl;
    {
        u32 dummy = REG_DMA0SAD;
    }
    {
        u32 dummy = REG_DMA0SAD;
    }
    if (dmaNo == 0) {
        p->source = 0;
        p->destination = 0;
        p->control = 0x81400001;
    }
    {
        u32 dummy = REG_DMA0SAD;
    }
    {
        u32 dummy = REG_DMA0SAD;
    }
}
