/* Keep the pool header initialised here. The code needs two references to its address. */
#include <nitro/mi.h>

typedef struct {
    const void *active;
    char rest[0x168];
} Entry;

typedef struct {
    Entry *entries;
    int count;
} Pool;

extern void *Task_PostLocked(int size, int alignment, int group);
extern void Task_InvokeLocked(void *block);

typedef struct {
    int w[3];
} Blob020be754;

typedef struct {
    unsigned char byte0;
    char pad1[3];
    unsigned short half4;
    unsigned short half6;
    char pad8[0x14];
    int word1c;
} Work0219a8f4;

extern Blob020be754 data_020be660;
extern Work0219a8f4 data_0219a814;
extern int Script_SetModelRanges(void *a0);
extern int Script_ReleaseModel(Entry *o);
Pool data_0219a80c = { 0 };

int Script_InitModelPool(int count) {
    Blob020be754 blob;
    Pool *pool = &data_0219a80c;
    Work0219a8f4 *work;

    blob = data_020be660;
    work = &data_0219a814;
    Fill32(0, pool, 0x38); /* the whole split object */
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(Entry);

        pool->entries = Task_PostLocked(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    work->byte0 = 5;
    work->half4 = 0x80;
    work->half6 = 0x80;
    work->word1c = 0;
    Script_SetModelRanges(&blob);
    return 1;
}

int Script_FreeModelPool(void) {
    Pool *pool = &data_0219a80c;
    int i;

    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].active != 0) {
            Script_ReleaseModel(&pool->entries[i]);
        }
    }
    if (pool->entries != 0) {
        Task_InvokeLocked(pool->entries);
        pool->entries = 0;
    }
    return 1;
}

int Script_ResetModelDrawCounter(void) {
    *(unsigned short *)((char *)&data_0219a80c + 0x34) = 0; /* the counter */
    return 1;
}

Entry *Script_CreateModel(const void *value) {
    Pool *pool = &data_0219a80c;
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
