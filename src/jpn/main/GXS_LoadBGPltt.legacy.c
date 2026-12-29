#include "../game/gx_dma.h"
#include <nitro/gx_load.h>
#include <nitro/mi.h>

#define PLTT_DB_BG 0x05000400 /* the sub engine's background palette */

void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size) {
    int channel = gGxDmaChannel;

    if (channel != -1 && size > 0x1c) {
        MI_DmaCopy16(channel, src, (void *)(offset + PLTT_DB_BG), size);
    } else {
        MIi_CpuCopy16(src, (void *)(offset + PLTT_DB_BG), size);
    }
}
