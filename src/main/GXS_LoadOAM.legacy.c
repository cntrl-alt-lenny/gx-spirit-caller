#include <nitro/mi.h>

typedef unsigned int u32;

extern int gGxDmaChannel;

void GXS_LoadOAM(void *dst, int off, u32 len) {
    int handle = gGxDmaChannel;
    if (handle != -1 && len > 0x30) {
        MI_DmaCopy32(handle, dst, (void *)(off + 0x07000400), len);
    } else {
        Copy32(dst, (void *)(off + 0x07000400), len);
    }
}
