/* Keep the pool header initialised here. The code needs two references to its address. */
#include <nitro/mi.h>

typedef struct {
    const void *active;
    char rest[0xdc];
} Entry;

typedef struct {
    Entry *entries;
    int count;
} Pool;

extern void *Task_PostLocked(int size, int alignment, int group);
extern void Task_InvokeLocked(void *block);
extern int Script_ReleaseBackground(Entry *o);
Pool data_0219a924 = { 0 };

int Script_InitBackgroundPool(int count) {
    Pool *pool = &data_0219a924;

    Fill32(0, pool, sizeof(Pool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(Entry);

        pool->entries = Task_PostLocked(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    return 1;
}

int Script_FreeBackgroundPool(void) {
    Pool *pool = &data_0219a924;
    int i;

    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].active != 0) {
            Script_ReleaseBackground(&pool->entries[i]);
        }
    }
    if (pool->entries != 0) {
        Task_InvokeLocked(pool->entries);
        pool->entries = 0;
    }
    *(unsigned short *)0x05000000 = 0;
    *(unsigned short *)0x05000400 = 0;
    return 1;
}

Entry *Script_CreateBackground(const void *value) {
    Pool *pool = &data_0219a924;
    Entry *slot;
    int i;

    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].active == 0) {
            break;
        }
    }
    if (i >= pool->count) {
        return 0;
    }
    slot = &pool->entries[i];
    Fill32(0, slot, sizeof(Entry));
    slot->active = value;
    return slot;
}
