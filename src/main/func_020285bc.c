/* func_020285bc..func_02028790: pool manager over data_0219a92c.
 *
 * These functions share a file because the pool header is defined here, with
 * an initialiser. mwcc 2.0 then reads its fields through the section (.bss+0)
 * and forms its address through the symbol, so each function holds two pool
 * words for one address. An extern or tentative declaration merges them.
 */
#include <nitro/mi.h>

typedef struct { int active; char rest[0x198]; } Entry;
typedef struct { Entry *entries; int count; } Pool;
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(void *p);
extern int func_02028804(Entry *o);extern int func_020211a4(int arg0);
extern void Layer_SetSpriteMapping(int a, int b);
extern void func_0201e7e0(void);
extern void SpriteList_Create(int a);
extern void SpriteList_Free(int a);
extern void SpriteList_Clear(int a);
extern void SpriteList_Send(int a);

Pool data_0219a92c = {0};

int func_020285bc(int count)
{
    Pool *pool = &data_0219a92c;
    Fill32(0, pool, sizeof(Pool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(Entry);
        pool->entries = Task_PostLocked(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    if (func_020211a4(0) != 0) {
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

int func_020286a0(void)
{
    Pool *pool = &data_0219a92c;
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].active != 0) func_02028804(&pool->entries[i]);
    }
    if (pool->entries != 0) {
        Task_InvokeLocked(pool->entries);
        pool->entries = 0;
    }
    if (func_020211a4(0) != 0) {
        SpriteList_Clear(1);
        SpriteList_Clear(2);
        SpriteList_Send(1);
        SpriteList_Send(2);
        SpriteList_Free(1);
        SpriteList_Free(2);
    }
    return 1;
}

int func_02028754(void)
{
    if (func_020211a4(0)) {
        SpriteList_Send(1);
        SpriteList_Send(2);
        SpriteList_Clear(1);
        SpriteList_Clear(2);
    }
    return 1;
}

Entry *func_02028790(int value)
{
    Pool *pool = &data_0219a92c;
    Entry *slot;
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].active == 0) break;
    }
    if (i >= pool->count) return 0;
    slot = &pool->entries[i];
    Fill32(0, slot, sizeof(Entry));
    slot->active = value;
    return slot;
}
