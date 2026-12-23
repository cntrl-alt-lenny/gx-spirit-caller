/* NNS_G2dEntryOamManagerOam: append count entries to the bank's attribute table. Returns 0,
 * storing nothing, when they do not fit. */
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
typedef struct { u16 x, y, z, pad; } Entry;
typedef struct {
    u16 slots[0x80];
    Entry attrs[0x80];
    u16 extra[0x20];
} Bank;                     /* 0x540 bytes */
extern Bank data_021a0814[];

/* How many entries are left between the cursor and the end of the area. */
static inline u16 capacity(const Area *a) {
    u16 count;
    int valid;
    int to = a->to;
    u16 current = a->current;

    valid = 0;
    if (current <= to + 1) {
        if (a->from <= (u32)to) valid = 1;
    }
    if (valid) count = to - current + 1;
    else count = 0;
    return count;
}

static inline int has_space(const Area *a, u32 needed) {
    return capacity(a) >= needed ? 1u : 0u;
}

int NNS_G2dEntryOamManagerOam(State *s, Entry *values, int count) {
    if (has_space(&s->slots, count)) {
        int i;
        Entry *dest;
        u32 base = s->index;

        base *= 0x540;
        base += (u32)data_021a0814;
        dest = (Entry *)(base + 0x100) + s->slots.current;
        for (i = 0; i < count; i++) {
            dest[i].x = values->x;
            dest[i].y = values->y;
            dest[i].z = values->z;
            values++;
            s->slots.current++;
        }
        return 1;
    }
    return 0;
}
