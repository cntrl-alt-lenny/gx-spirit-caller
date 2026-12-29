#include "../game/gx_dma.h"
#include "../game/vram_banks.h"
#include <nitro/g2.h>
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned int u32;

void Vram_LoadSubBg3Map(const void *src, int offset, u32 size) {
    u8 *p = (u8 *)G2S_GetBG3ScrPtr();
    int handle = gGxDmaChannel;
    if (handle != -1 && size > 0x1c) {
        MI_DmaCopy16(handle, src, p + offset, size);
    } else {
        MIi_CpuCopy16(src, p + offset, size);
    }
}
