#include "../game/gx_dma.h"
#include "../game/display_load.h"
#include <nitro/g2.h>
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned int u32;

void GX_LoadBG2Char(const void *src, unsigned int offset, u32 size) {
    u8 *p = G2_GetBG2CharPtr();
    int handle = gGxDmaChannel;
    if (handle != -1 && size > 0x30) {
        MI_DmaCopy32(handle, src, p + offset, size);
    } else {
        Copy32(src, p + offset, size);
    }
}
