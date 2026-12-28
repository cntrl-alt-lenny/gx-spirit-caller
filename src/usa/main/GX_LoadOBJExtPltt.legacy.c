#include <nitro/mi.h>
#include <nitro/mi_dma.h>

extern int gObjExtPlttAddress;
extern int gGxDmaChannel;

void GX_LoadOBJExtPltt(void *src, int offset, int size) {
    char *dst = (char *)gObjExtPlttAddress + offset;
    int handle = gGxDmaChannel;
    if (handle != -1) {
        MI_DmaCopy32Async(handle, src, dst, size, 0, 0);
    } else {
        Copy32(src, dst, size);
    }
}
