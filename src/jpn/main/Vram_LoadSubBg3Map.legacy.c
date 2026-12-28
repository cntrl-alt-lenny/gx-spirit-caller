#include <nitro/g2.h>
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned int u32;

extern int gGxDmaChannel;

void Vram_LoadSubBg3Map(void *a, int b, u32 c) {
    u8 *p = (u8 *)G2S_GetBG3ScrPtr();
    int handle = gGxDmaChannel;
    if (handle != -1 && c > 0x1c) {
        MI_DmaCopy16(handle, a, p + b, c);
    } else {
        MIi_CpuCopy16(a, p + b, c);
    }
}
