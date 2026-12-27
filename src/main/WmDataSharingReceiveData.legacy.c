#include <nitro/mi.h>
#include <nitro/os_irq.h>

typedef unsigned short u16;
typedef struct {
    u16 pending;
    u16 received;
    char data[0x1fc];
} Block;

typedef struct Grid {
    Block blocks[4];
    u16 values[4];
    u16 index;
    u16 next;
    u16 field80c;
    u16 mask;
    u16 stride;
    char pad812[6];
    u16 mode;
} Grid;
extern void *WmGetSharedDataAddress(Grid *grid, int mask, char *data, int bits);

void WmDataSharingReceiveData(Grid *g, int bit, void *src) {
    u16 mask = 1 << bit;
    u16 index;
    void *dst;
    int irq;

    if (!(g->mask & mask)) {
        return;
    }
    index = g->index;
    if (!(mask & g->blocks[index].pending)) {
        if (g->mode != 1) {
            return;
        }
        index = (index + 1) & 3;
        if (!(mask & g->blocks[index].pending)) {
            return;
        }
    }
    dst = WmGetSharedDataAddress(g, g->mask, g->blocks[index].data, bit);
    if (src) {
        MIi_CpuCopy16(src, dst, g->stride);
    } else {
        MIi_CpuClear16(0, dst, g->stride);
    }
    irq = OS_DisableIrq();
    g->blocks[index].pending &= ~mask;
    g->blocks[index].received |= mask;
    OS_RestoreIrq(irq);
}
