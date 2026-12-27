/* Keep the pool header initialised here. The code needs two references to its address. */
#include <nitro/mi.h>

typedef struct {
    const void *active;
    char rest[0x198];
} Entry;

typedef struct {
    Entry *entries;
    int count;
} Pool;

extern void *Task_PostLocked(int size, int alignment, int group);
extern void Task_InvokeLocked(void *block);
extern int Script_ReleaseSprite(Entry *o);
extern int ScriptPlayer_GetOption(int option);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201e7e0(void);
extern void SpriteList_Create(int engines);
extern void SpriteList_Free(int engine);
extern void SpriteList_Clear(int engine);
extern void SpriteList_Send(int engine);
Pool data_0219a92c = { 0 };

int Script_InitSpritePool(int count) {
    Pool *pool = &data_0219a92c;

    Fill32(0, pool, sizeof(Pool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(Entry);

        pool->entries = Task_PostLocked(size, 4, 0);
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
        func_0201e7e0();
        SpriteList_Create(1);
        SpriteList_Create(2);
    }
    return 1;
}

int Script_FreeSpritePool(void) {
    Pool *pool = &data_0219a92c;
    int i;

    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].active != 0) {
            Script_ReleaseSprite(&pool->entries[i]);
        }
    }
    if (pool->entries != 0) {
        Task_InvokeLocked(pool->entries);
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

Entry *Script_CreateSprite(const void *value) {
    Pool *pool = &data_0219a92c;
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
