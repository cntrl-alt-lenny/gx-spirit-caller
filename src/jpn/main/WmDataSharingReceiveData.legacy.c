#include <nitro/mi.h>
#include <nitro/os_irq.h>

typedef unsigned short u16;
#include "game/wm_sharing.h"

extern void *WmGetSharedDataAddress(WmDataSharing *grid, int mask, unsigned char *data, int bits);

void WmDataSharingReceiveData(WmDataSharing *g, int bit, void *src) {
    u16 mask = 1 << bit;
    u16 index;
    void *dst;
    int irq;

    if (!(g->aids & mask)) {
        return;
    }
    index = g->fillIndex;
    if (!(mask & g->sets[index].aids)) {
        if (g->isDouble != 1) {
            return;
        }
        index = (index + 1) & 3;
        if (!(mask & g->sets[index].aids)) {
            return;
        }
    }
    dst = WmGetSharedDataAddress(g, g->aids, g->sets[index].data, bit);
    if (src) {
        MIi_CpuCopy16(src, dst, g->stride);
    } else {
        MIi_CpuClear16(0, dst, g->stride);
    }
    irq = OS_DisableIrq();
    g->sets[index].aids &= ~mask;
    g->sets[index].receivedAids |= mask;
    OS_RestoreIrq(irq);
}
