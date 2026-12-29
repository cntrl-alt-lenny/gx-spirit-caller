/* Keep the pool header initialised here. The code needs two references to its address. */
#include "../game/script_layers.h"
#include <nitro/mi.h>

#include "../game/script_objects.h"

typedef struct {
    ScriptBackground *entries;
    int count;
} ScriptBackgroundPool;

ScriptBackgroundPool gScriptBackgroundPool = { 0 };

int Script_InitBackgroundPool(int count) {
    ScriptBackgroundPool *pool = &gScriptBackgroundPool;

    Fill32(0, pool, sizeof(ScriptBackgroundPool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(ScriptBackground);

        pool->entries = Memory_AllocForGroup(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    return 1;
}

int Script_FreeBackgroundPool(void) {
    ScriptBackgroundPool *pool = &gScriptBackgroundPool;
    int i;

    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].state.pc != 0) {
            Script_ReleaseBackground(&pool->entries[i]);
        }
    }
    if (pool->entries != 0) {
        Memory_FreeBlock(pool->entries);
        pool->entries = 0;
    }
    *(unsigned short *)0x05000000 = 0;
    *(unsigned short *)0x05000400 = 0;
    return 1;
}

ScriptBackground *Script_CreateBackground(const void *value) {
    ScriptBackgroundPool *pool = &gScriptBackgroundPool;
    ScriptBackground *slot;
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
    Fill32(0, slot, sizeof(ScriptBackground));
    slot->state.pc = (u32 *)value;
    return slot;
}
