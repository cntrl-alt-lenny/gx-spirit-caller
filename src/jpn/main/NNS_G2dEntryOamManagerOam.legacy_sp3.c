#include "game/oam_manager.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u16 attr0, attr1, attr2, matrixCoefficient;
} Entry;

typedef struct {
    u16 spriteOwner[0x80];
    Entry attrs[0x80];
    u16 affineOwner[0x20];
} Bank; /* 0x540 bytes */
extern Bank gNNS_G2dOamManagerBuffers[];
/* How many entries are left between the cursor and the end of the area. */
static inline u16 capacity(const OamArea *a) {
    u16 count;
    int valid;
    int to = a->to;
    u16 current = a->current;

    valid = 0;
    if (current <= to + 1) {
        if (a->from <= (u32)to) {
            valid = 1;
        }
    }
    if (valid) {
        count = to - current + 1;
    } else {
        count = 0;
    }
    return count;
}

static inline int has_space(const OamArea *a, u32 needed) {
    return capacity(a) >= needed ? 1u : 0u;
}

int NNS_G2dEntryOamManagerOam(OamManager *manager, Entry *entries, int count) {
    if (has_space(&manager->sprites, count)) {
        int i;
        Entry *dest;
        u32 base = manager->index;

        base *= 0x540;
        base += (u32)gNNS_G2dOamManagerBuffers;
        dest = (Entry *)(base + 0x100) + manager->sprites.current;
        for (i = 0; i < count; i++) {
            dest[i].attr0 = entries->attr0;
            dest[i].attr1 = entries->attr1;
            dest[i].attr2 = entries->attr2;
            entries++;
            manager->sprites.current++;
        }
        return 1;
    }
    return 0;
}
