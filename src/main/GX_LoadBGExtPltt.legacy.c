#include <nitro/mi.h>
#include <nitro/mi_dma.h>

extern int gGxDmaChannel;
extern int data_021a632c;
extern int data_021a6330;

void GX_LoadBGExtPltt(void *src, int offset, int size) {
    int base0 = data_021a6330;
    int base1 = data_021a632c;
    char *dst = ((char *)base0 + offset) - base1;
    int handle = gGxDmaChannel;
    if (handle != -1) {
        MI_DmaCopy32Async(handle, src, dst, size, 0, 0);
    } else {
        Copy32(src, dst, size);
    }
}
