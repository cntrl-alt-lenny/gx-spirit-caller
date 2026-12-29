#include "../game/gx_dma.h"
#include "../game/vram_banks.h"
#include "../game/prototypes.h"
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned int u32;

void Vram_LoadSubBg0Tiles(void *a, int b, u32 c) {
    u8 *p = Vram_GetSubBg0TileBase();
    int handle = gGxDmaChannel;
    if (handle != -1 && c > 0x30) {
        MI_DmaCopy32(handle, a, p + b, c);
    } else {
        Copy32(a, p + b, c);
    }
}
