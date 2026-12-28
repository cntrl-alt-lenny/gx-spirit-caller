typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u16 from, to, current;
} Area;

typedef struct {
    int index;
    Area slots;
    Area extra;
    u16 id;
    int active;
} State;

typedef struct {
    u16 x, y, z, pad;
} Entry;

typedef struct {
    u16 slots[0x80];
    Entry attrs[0x80];
    u16 extra[0x20];
} Bank; /* 0x540 bytes */
extern Bank gNNS_G2dOamManagerBuffers[];
/* How many entries are left between the cursor and the end of the area. */
static inline u16 capacity(const Area *a) {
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

static inline int has_space(const Area *a, u32 needed) {
    return capacity(a) >= needed ? 1u : 0u;
}

int NNS_G2dEntryOamManagerOam(State *manager, Entry *entries, int count) {
    if (has_space(&manager->slots, count)) {
        int i;
        Entry *dest;
        u32 base = manager->index;

        base *= 0x540;
        base += (u32)gNNS_G2dOamManagerBuffers;
        dest = (Entry *)(base + 0x100) + manager->slots.current;
        for (i = 0; i < count; i++) {
            dest[i].x = entries->x;
            dest[i].y = entries->y;
            dest[i].z = entries->z;
            entries++;
            manager->slots.current++;
        }
        return 1;
    }
    return 0;
}
