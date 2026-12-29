#include "../game/display_load.h"
#include <nitro/mi.h>
#include <nitro/mi_dma.h>

extern int gGxDmaChannel;
extern int gGxBgExtPlttStartOffset;
extern int gGxBgExtPlttLoadAddress;

void GX_LoadBGExtPltt(void *src, int offset, int size) {
    int base0 = gGxBgExtPlttLoadAddress;
    int base1 = gGxBgExtPlttStartOffset;
    char *dst = ((char *)base0 + offset) - base1;
    int handle = gGxDmaChannel;
    if (handle != -1) {
        MI_DmaCopy32Async(handle, src, dst, size, 0, 0);
    } else {
        Copy32(src, dst, size);
    }
}
