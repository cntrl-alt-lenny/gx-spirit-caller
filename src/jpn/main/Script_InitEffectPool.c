/* Keep the pool header initialised here. The code needs two references to its address. */
#include <nitro/mi.h>

#include "../game/script_objects.h"

typedef struct {
    ScriptEffect *entries;
    int count;
} Pool;

extern void *Memory_AllocForGroup(int size, int alignment, int group);
extern void Memory_FreeBlock(void *block);
extern int Script_ResetDisplayEffects(void);
extern int Script_ResetEffect(ScriptEffect *o);
Pool gScriptEffectPool = { 0 };

int Script_InitEffectPool(int count) {
    Pool *pool = &gScriptEffectPool;

    Fill32(0, pool, sizeof(Pool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(ScriptEffect);

        pool->entries = Memory_AllocForGroup(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    Script_ResetDisplayEffects();
    return 1;
}

int Script_FreeEffectPool(void) {
    Pool *pool = &gScriptEffectPool;

    if (pool->entries != 0) {
        Memory_FreeBlock(pool->entries);
        pool->entries = 0;
    }
    Script_ResetDisplayEffects();
    return 1;
}

ScriptEffect *Script_CreateEffect(const void *value) {
    Pool *pool = &gScriptEffectPool;
    ScriptEffect *slot;
    int i;

    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].state.pc == 0) {
            break;
        }
    }
    if (i >= pool->count) {
        return 0;
    }
    slot = &pool->entries[i];
    Fill32(0, slot, sizeof(ScriptEffect));
    slot->state.commands = value;
    Script_ResetEffect(slot);
    return slot;
}
