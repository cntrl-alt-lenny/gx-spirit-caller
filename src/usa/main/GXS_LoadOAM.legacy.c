#include <nitro/mi.h>

typedef unsigned int u32;

extern int data_021023bc;

void GXS_LoadOAM(void *dst, int off, u32 len) {
    int handle = data_021023bc;
    if (handle != -1 && len > 0x30) {
        MI_DmaCopy32(handle, dst, (void *)(off + 0x07000400), len);
    } else {
        Copy32(dst, (void *)(off + 0x07000400), len);
    }
}
