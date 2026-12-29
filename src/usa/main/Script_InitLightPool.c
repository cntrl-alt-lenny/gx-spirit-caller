/* Keep the pool header initialised here. The code needs two references to its address. */
#include "../game/script_views.h"
#include <nitro/mi.h>

#include "../game/script_objects.h"

typedef struct {
    ScriptLightSet *entries;
    int count;
} ScriptLightPool;

ScriptLightPool gScriptLightPool = { 0 };

int Script_InitLightPool(int count) {
    ScriptLightPool *pool = &gScriptLightPool;

    Fill32(0, pool, sizeof(ScriptLightPool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(ScriptLightSet);

        pool->entries = Memory_AllocForGroup(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    return 1;
}

int Script_FreeLightPool(void) {
    ScriptLightPool *pool = &gScriptLightPool;

    if (pool->entries != 0) {
        Memory_FreeBlock(pool->entries);
        pool->entries = 0;
    }
    return 1;
}

ScriptLightSet *Script_CreateLightSet(const void *value) {
    ScriptLightPool *pool = &gScriptLightPool;
    ScriptLightSet *slot;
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
    Fill32(0, slot, sizeof(ScriptLightSet));
    slot->state.commands = value;
    Script_ResetLights(slot);
    return slot;
}
