typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u16 from, to, current;
} OamRange;

typedef struct {
    int engine;
    OamRange sprites;
    OamRange matrices;
    u16 id;
    int copyWholeRange;
} OamManager;

typedef struct {
    u16 spriteOwner[128];
    u16 attributes[512];
    u16 affineOwner[32];
} Bank;

extern Bank gNNS_G2dOamManagerBuffers[];
extern u16 gOamManagerNextId;
/* This caller computes the destination as an integer. Pointer arithmetic changes reserve. */
extern void MIi_CpuClear16(int value, void *dst, unsigned int size);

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
    /* The original tests both endpoints but leaves the last one free. */
    MIi_CpuClear16(id, (void *)((int)table + from * 2), (to - from) * 2);
}

static inline u16 *extra_table(int engine) {
    Bank *bank = &gNNS_G2dOamManagerBuffers[engine];

    return bank->affineOwner;
}

static inline u16 new_id(void) {
    return gOamManagerNextId++;
}

int NNS_G2dGetNewOamManagerInstance(OamManager *manager, u16 first, u16 count,
    u16 firstMatrix, u16 matrixCount, int engine) {
    Bank *bank = &gNNS_G2dOamManagerBuffers[engine];

    {
        u16 last = first + (count - 1);
        u16 *table = bank->spriteOwner;

        if (all_free(table, first, last)) {
            manager->id = new_id();
            manager->sprites.from = first;
            manager->sprites.to = last;
            manager->sprites.current = first;
            reserve(table, first, last, manager->id);
        } else {
            return 0;
        }
    }
    {
        u16 *table = extra_table(engine);

        if (matrixCount == 0) {
            manager->matrices.from = 32;
            manager->matrices.to = 0;
            manager->matrices.current = manager->matrices.from;
        } else {
            u16 last = firstMatrix + (matrixCount - 1);

            if (all_free(table, firstMatrix, last)) {
                manager->matrices.from = firstMatrix;
                manager->matrices.to = last;
                manager->matrices.current = firstMatrix;
                reserve(table, firstMatrix, last, manager->id);
            } else {
                return 0;
            }
        }
    }
    manager->copyWholeRange = 0;
    manager->engine = engine;
    return 1;
}
