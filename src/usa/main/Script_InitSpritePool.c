/* Keep the pool header initialised here. The code needs two references to its address. */
#include <nitro/mi.h>

#include "../game/script_objects.h"

typedef struct {
    ScriptSprite *entries;
    int count;
} Pool;

extern void *Memory_AllocForGroup(int size, int alignment, int group);
extern void Memory_FreeBlock(void *block);
extern int ScriptPlayer_GetOption(int option);
Pool gScriptSpritePool = { 0 };

int Script_InitSpritePool(int count) {
    Pool *pool = &gScriptSpritePool;

    Fill32(0, pool, sizeof(Pool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(ScriptSprite);

        pool->entries = Memory_AllocForGroup(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    if (ScriptPlayer_GetOption(0) != 0) {
        unsigned int *reg0 = (unsigned int *)0x4000000;
        unsigned int *reg1 = (unsigned int *)0x4001000;
        unsigned int mask = 0xffcfffef;

        *reg0 = (*reg0 & mask) | 0x10 | 0x200000;
        *reg1 = (*reg1 & mask) | 0x10 | 0x200000;
        Layer_SetSpriteMapping(4, 2);
        Layer_SetSpriteMapping(9, 2);
        Sprite_DoNothing();
        SpriteList_Create(1);
        SpriteList_Create(2);
    }
    return 1;
}

int Script_FreeSpritePool(void) {
    Pool *pool = &gScriptSpritePool;
    int i;

    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].state.pc != 0) {
            Script_ReleaseSprite(&pool->entries[i]);
        }
    }
    if (pool->entries != 0) {
        Memory_FreeBlock(pool->entries);
        pool->entries = 0;
    }
    if (ScriptPlayer_GetOption(0) != 0) {
        SpriteList_Clear(1);
        SpriteList_Clear(2);
        SpriteList_Send(1);
        SpriteList_Send(2);
        SpriteList_Free(1);
        SpriteList_Free(2);
    }
    return 1;
}

int Script_SendSpriteLists(void) {
    if (ScriptPlayer_GetOption(0)) {
        SpriteList_Send(1);
        SpriteList_Send(2);
        SpriteList_Clear(1);
        SpriteList_Clear(2);
    }
    return 1;
}

ScriptSprite *Script_CreateSprite(const void *value) {
    Pool *pool = &gScriptSpritePool;
    ScriptSprite *slot;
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
    Fill32(0, slot, sizeof(ScriptSprite));
    slot->state.pc = (u32 *)value;
    return slot;
}
