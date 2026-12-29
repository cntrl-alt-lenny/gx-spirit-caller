#include "../game/texture_vram.h"
#include "../game/texture_region.h"

typedef unsigned int u32;

static inline int front(u32 size, u32 *address) {
    int i;
    TextureRegion *s;
    TextureRegion *other;
    u32 half = size >> 1;

    for (i = 0; i < 2; i++) {
        s = gGfdPairedTextureSearchOrder[i];
        if (s->enabled == 0) {
            continue;
        }
        if (s->end - s->start < size) {
            continue;
        }
        switch (s->kind) {
        case 0:
            other = &gGfdFrmTexVramRegion1;
            break;
        case 3:
            other = &gGfdFrmTexVramRegion2;
            break;
        default:
            other = 0;
            break;
        }
        if (other->enabled == 0) {
            continue;
        }
        if (other->end - other->start < half) {
            continue;
        }
        {
            u32 start = s->start;

            s->start = start + size;
            other->start += half;
            *address = start + s->offset;
        }
        return 1;
    }
    return 0;
}

static inline int back(u32 size, u32 *address) {
    int i;

    for (i = 0; i < 5; i++) {
        TextureRegion *s = gGfdNormalTextureSearchOrder[i];

        if (s->enabled == 0) {
            continue;
        }
        if (s->end - s->start < size) {
            continue;
        }
        s->end -= size;
        *address = s->end + s->offset;
        return 1;
    }
    return 0;
}

u32 NNS_GfdAllocFrmTexVram(u32 size, u32 mode, int unused) {
    u32 address;
    u32 aligned;
    int found;

    if (size == 0) {
        aligned = 16;
    } else {
        aligned = (size + 15) & ~15;
    }
    if (aligned >= 0x7fff0) {
        return 0;
    }
    if (mode != 0) {
        found = front(aligned, &address);
    } else {
        found = back(aligned, &address);
    }
    if (found != 0) {
        return ((address >> 3) & 0xffff) | ((aligned >> 4) << 16) | (mode << 31);
    }
    return 0;
}
