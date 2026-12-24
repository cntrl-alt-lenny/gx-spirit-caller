#include <nitro/mi.h>

typedef unsigned int u32;

extern int gGxDmaChannel;

void GXS_LoadBGPltt(void *a, int b, u32 n) {
    int handle = gGxDmaChannel;
    if (handle != -1 && n > 0x1c) {
        MI_DmaCopy16(handle, a, (void *)(b + 0x05000400), n);
    } else {
        MIi_CpuCopy16(a, (void *)(b + 0x05000400), n);
    }
}
