#include <nitro/mi.h>
#include <nitro/mi_dma.h>

extern int data_021a6324;
extern int gGxDmaChannel;

void GX_LoadOBJExtPltt(void *a, int b, int n) {
    char *dst = (char *)data_021a6324 + b;
    int handle = gGxDmaChannel;
    if (handle != -1) {
        MI_DmaCopy32Async(handle, a, dst, n, 0, 0);
    } else {
        Copy32(a, dst, n);
    }
}
