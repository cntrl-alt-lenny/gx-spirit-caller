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
    u16 slots[0x80];
    u16 attrs[0x200];
    u16 extra[0x20];
} Bank;

extern Bank gNNS_G2dOamManagerBuffers[];
extern u16 gOamManagerNextId;
/* This caller computes the destination as an integer. Pointer arithmetic changes reserve. */
extern void MIi_CpuClear16(int value, int dst, int size);

static inline int all_free(u16 *table, u16 from, u16 to) {
    u16 *p = (u16 *)((char *)table + from * 2);
    u16 *end = (u16 *)((char *)table + to * 2);
    while (p <= end) {
        if (*p != 0xffff) {
            return 0;
        }
        p++;
    }
    return 1;
}

static inline void reserve(u16 *table, u16 from, u16 to, u16 id) {
    MIi_CpuClear16(id, (int)table + from * 2, (to - from) * 2);
}

static inline u16 *extra_table(int index) {
    Bank *bank = &gNNS_G2dOamManagerBuffers[index];

    return bank->extra;
}

static inline u16 new_id(void) {
    return gOamManagerNextId++;
}

int NNS_G2dGetNewOamManagerInstance(State *s, u16 first, u16 count, u16 first2, u16 count2,
    int index) {
    Bank *bank = &gNNS_G2dOamManagerBuffers[index];

    {
        u16 last = first + (count - 1);
        u16 *table = bank->slots;

        if (all_free(table, first, last)) {
            s->id = new_id();
            s->slots.from = first;
            s->slots.to = last;
            s->slots.current = first;
            reserve(table, first, last, s->id);
        } else {
            return 0;
        }
    }
    {
        u16 *table = extra_table(index);

        if (count2 == 0) {
            s->extra.from = 0x20;
            s->extra.to = 0;
            s->extra.current = s->extra.from;
        } else {
            u16 last = first2 + (count2 - 1);

            if (all_free(table, first2, last)) {
                s->extra.from = first2;
                s->extra.to = last;
                s->extra.current = first2;
                reserve(table, first2, last, s->id);
            } else {
                return 0;
            }
        }
    }
    s->active = 0;
    s->index = index;
    return 1;
}
