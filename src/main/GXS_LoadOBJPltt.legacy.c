#include <nitro/mi.h>

typedef unsigned int u32;

extern int data_0210249c;

void GXS_LoadOBJPltt(void *a, int b, u32 n) {
    int handle = data_0210249c;
    if (handle != -1 && n > 0x1c) {
        MI_DmaCopy16(handle, a, (void *)(b + 0x05000600), n);
    } else {
        MIi_CpuCopy16(a, (void *)(b + 0x05000600), n);
    }
}
