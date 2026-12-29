#include "../game/gx_dma.h"
#include <nitro/mi.h>

void GX_LoadBGPltt(void *src, int offset, unsigned int size) {
    if (gGxDmaChannel != -1 && size > 0x1c) {
        MI_DmaCopy16(gGxDmaChannel, src, (unsigned char *)0x05000000 + offset, size);
        return;
    }
    MIi_CpuCopy16(src, (unsigned char *)0x05000000 + offset, size);
}
