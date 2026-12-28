#include "../game/prototypes.h"
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned int u32;

extern int gGxDmaChannel;

void GXS_LoadBG1Char(const void *src, unsigned int offset, u32 size) {
    u8 *p = Vram_GetBankBaseE();
    int handle = gGxDmaChannel;
    if (handle != -1 && size > 0x30) {
        MI_DmaCopy32(handle, src, p + offset, size);
    } else {
        Copy32(src, p + offset, size);
    }
}
