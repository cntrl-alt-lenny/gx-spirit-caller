/* GX_LoadOAM: if the global DMA handle is valid (!=-1) and the byte
 * count exceeds 0x30, route through MI_DmaCopy32; otherwise fall back
 * to a synchronous Copy32. The src pointer is biased by 0x7000000. `n`
 * must be unsigned (target uses `bls`, an unsigned compare). */
#include <nitro/mi.h>

extern int gGxDmaChannel;

void GX_LoadOAM(void *dst, int src, unsigned int n) {
    int handle = gGxDmaChannel;

    if (handle != -1 && n > 0x30) {
        MI_DmaCopy32(handle, dst, (void *)(src + 0x7000000), n);
    } else {
        Copy32(dst, (void *)(src + 0x7000000), n);
    }
}
