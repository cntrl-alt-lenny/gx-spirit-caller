#include <nitro/os_cache.h>

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    int index;
    u16 first, last, previous, start;
    u16 end;
    u16 saved;
    int pad10;
    int active;
} State;

typedef unsigned char Bank[0x540];
extern Bank gNNS_G2dOamManagerBuffers[];
extern void (*gNNS_G2dCopySpriteFuncs[])(void *, int, u32);
extern void GX_LoadOAM(const void *src, unsigned int offset, unsigned int size);
extern void GXS_LoadOAM(const void *src, unsigned int offset, u32 size);

static inline int valid_range(State *s) {
    int valid = 0;

    if (s->saved <= s->end + 1) {
        if (s->start <= (u32)s->end) {
            valid = 1;
        }
    }
    return valid;
}

void NNS_G2dApplyOamManagerToHW(State *s) {
    if (s->active) {
        int index = s->index;
        unsigned char *ptr = gNNS_G2dOamManagerBuffers[index] + 0x100 + s->first * 8;
        u16 size = (s->last - s->first + 1) * 8;
        u16 off = s->first << 3;

        DC_FlushRange(ptr, size);
        switch (index) {
        case 0:
            GX_LoadOAM(ptr, off, size);
            break;
        case 1:
            GXS_LoadOAM(ptr, off, size);
            break;
        }
    } else {
        unsigned char *base = gNNS_G2dOamManagerBuffers[s->index] + 0x100;
        unsigned char *ptr = (unsigned char *)(base + s->first * 8);
        u16 count = s->last - s->first + 1;
        u16 off = s->first << 3;
        u16 i;

        void (*copy)(void *, int, u32) = gNNS_G2dCopySpriteFuncs[s->index];
        for (i = 0; i < count; i++) {
            copy(ptr, off, 6);
            off += 8;
            ptr += 8;
        }
        if (valid_range(s)) {
            u32 base = s->index;

            base *= 0x540;
            base += (u32)gNNS_G2dOamManagerBuffers;
            base += 0x100;
            unsigned char *ptr = (unsigned char *)(base + s->start * 32);
            u16 count = ((State *)s)->end - s->start + 1;
            u16 off = s->start << 5;
            u16 i;

            void (*copy)(void *, int, u32) = gNNS_G2dCopySpriteFuncs[s->index];
            for (i = 0; i < count; i++) {
                copy(ptr + 6, off + 6, 2);
                copy(ptr + 14, off + 14, 2);
                copy(ptr + 22, off + 22, 2);
                copy(ptr + 30, off + 30, 2);
                off += 32;
                ptr += 32;
            }
        }
    }
}
