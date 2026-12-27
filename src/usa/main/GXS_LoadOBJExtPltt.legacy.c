#include <nitro/mi.h>
#include <nitro/mi_dma.h>

extern int gGxDmaChannel;

void GXS_LoadOBJExtPltt(void *src, int offset, int size) {
    int handle = gGxDmaChannel;
    if (handle != -1) {
        MI_DmaCopy32Async(handle, src, (char *)(offset + 0x068a0000), size, 0, 0);
    } else {
        Copy32(src, (char *)(offset + 0x068a0000), size);
    }
}
