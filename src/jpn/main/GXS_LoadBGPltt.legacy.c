#include <nitro/mi.h>

typedef unsigned int u32;

extern int gGxDmaChannel;

void GXS_LoadBGPltt(void *src, int offset, u32 size) {
    int handle = gGxDmaChannel;
    if (handle != -1 && size > 0x1c) {
        MI_DmaCopy16(handle, src, (void *)(offset + 0x05000400), size);
    } else {
        MIi_CpuCopy16(src, (void *)(offset + 0x05000400), size);
    }
}
