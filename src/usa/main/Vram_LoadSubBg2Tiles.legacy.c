#include "../game/gx_dma.h"
#include "../game/vram_banks.h"
#include <nitro/g2.h>
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned int u32;

void Vram_LoadSubBg2Tiles(void *a, int b, u32 c) {
    u8 *p = G2S_GetBG2CharPtr();
    int handle = gGxDmaChannel;
    if (handle != -1 && c > 0x30) {
        MI_DmaCopy32(handle, a, p + b, c);
    } else {
        Copy32(a, p + b, c);
    }
}
