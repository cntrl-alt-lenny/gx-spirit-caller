#include <nitro/mi.h>
#include <nitro/os_cache.h>

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    int index;
    u16 first, last, previous, other, pad0c, saved;
    int pad10;
    int active;
} State;

typedef unsigned char Bank[0x540];
extern Bank gNNS_G2dOamManagerBuffers[];
extern int gGxDmaChannel;
extern void MI_DmaFill32(u32 dmaNo, void *src, u32 value, u32 size);

void NNS_G2dResetOamManagerBuffer(State *s) {
    if (s->active) {
        u32 size;
        u32 ptr;
        int valid = 0;

        if (s->previous <= s->last + 1) {
            if (s->first <= (u32)s->last) {
                valid = 1;
            }
        }
        if (!valid) {
            size = 0;
        } else {
            size = (u16)(s->last - s->first + 1) * 8;
        }
        ptr = s->index;
        ptr *= 0x540;
        ptr += (u32)gNNS_G2dOamManagerBuffers;
        ptr += 0x100;
        ptr += s->first * 8;
        DC_InvalidateRange((void *)ptr, size);
        if (gGxDmaChannel != -1) {
            MI_DmaFill32(gGxDmaChannel, (void *)ptr, 0xc0, size);
        } else {
            Fill32(0xc0, (void *)ptr, size);
        }
    } else {
        u32 base = s->index;
        u16 *ptr;

        base *= 0x540;
        base += (u32)gNNS_G2dOamManagerBuffers;
        base += 0x100;
        ptr = (u16 *)(base + s->first * 8);
        u16 count = s->last - s->first + 1;
        u16 i;

        for (i = 0; i < count; i++) {
            *ptr = 0xc0;
            ptr += 4;
        }
    }
    s->previous = s->first;
    s->saved = s->other;
}
