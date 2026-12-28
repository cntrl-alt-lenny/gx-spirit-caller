/* Keep the pool header initialised here. The code needs two references to its address. */
#include <nitro/mi.h>

typedef struct {
    const void *active;
    char rest[0xe8];
} Entry;

typedef struct {
    Entry *entries;
    int count;
} Pool;

extern void *Task_PostLocked(int size, int alignment, int group);
extern void Task_InvokeLocked(void *block);
extern int Script_ResetDisplayEffects(void);
extern int Script_ResetEffect(Entry *o);
Pool gScriptEffectPool = { 0 };

int Script_InitEffectPool(int count) {
    Pool *pool = &gScriptEffectPool;

    Fill32(0, pool, sizeof(Pool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(Entry);

        pool->entries = Task_PostLocked(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    Script_ResetDisplayEffects();
    return 1;
}

int Script_FreeEffectPool(void) {
    Pool *pool = &gScriptEffectPool;

    if (pool->entries != 0) {
        Task_InvokeLocked(pool->entries);
        pool->entries = 0;
    }
    Script_ResetDisplayEffects();
    return 1;
}

Entry *Script_CreateEffect(const void *value) {
    Pool *pool = &gScriptEffectPool;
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
    Script_ResetEffect(slot);
    return slot;
}
