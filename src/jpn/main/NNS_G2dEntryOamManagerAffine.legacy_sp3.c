/* NNS_G2dEntryOamManagerAffine: store one 2x2 matrix, shifted from 12 to 8 fraction bits, in
 * the bank's attribute table and return its index, or 0xfffe when full. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u16 from, to, current;
} Area;

typedef struct {
    int index;
    Area sprites;
    Area matrices;
    u16 id;
    int copyWholeRange;
} State;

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

int NNS_G2dEntryOamManagerAffine(State *s, int *values) {
    u16 index;
    u32 base;
    u16 *ptr;

    if (!has_space(&s->matrices, 1)) {
        return 0xfffe;
    }
    base = s->index;
    base *= 0x540;
    base += (u32)gNNS_G2dOamManagerBuffers;
    index = s->matrices.current;
    base += 0x100;
    ptr = (u16 *)(base + index * 32);
    ptr[3] = values[0] >> 4;
    ptr[7] = values[1] >> 4;
    ptr[11] = values[2] >> 4;
    ptr[15] = values[3] >> 4;
    s->matrices.current++;
    return index;
}
