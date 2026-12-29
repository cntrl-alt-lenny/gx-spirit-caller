/* Program one DMA channel, wait two reads of the DMA registers, and leave channel 0 in its
 * reset state (MIi_DmaSetParams_wait without the interrupt lock). */
#include "../../game/dma.h"

typedef unsigned int u32;
typedef volatile unsigned int vu32;

void MIi_DmaSetParams_wait_noInt(u32 dmaNo, u32 src, void *dest, u32 ctrl) {
    struct Channel { u32 source; void *destination; u32 control; };
    volatile struct Channel *p = (volatile struct Channel *)(dmaNo * 12 + 0x040000b0);

    p->source = src;
    p->destination = dest;
    p->control = ctrl;
    {
        u32 dummy = *(vu32 *)0x040000b0;
    }
    {
        u32 dummy = *(vu32 *)0x040000b0;
    }
    if (dmaNo == 0) {
        p->source = 0;
        p->destination = 0;
        p->control = 0x81400001;
    }
    {
        u32 dummy = *(vu32 *)0x040000b0;
    }
    {
        u32 dummy = *(vu32 *)0x040000b0;
    }
}
