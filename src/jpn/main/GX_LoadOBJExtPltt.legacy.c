#include "../game/gx_banks.h"
#include "../game/gx_dma.h"
#include <nitro/mi.h>
#include <nitro/mi_dma.h>

void GX_LoadOBJExtPltt(void *src, int offset, int size) {
    char *dst = (char *)gObjExtPlttAddress + offset;
    int handle = gGxDmaChannel;
    if (handle != -1) {
        MI_DmaCopy32Async(handle, src, dst, size, 0, 0);
    } else {
        Copy32(src, dst, size);
    }
}
