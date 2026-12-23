/* func_02028568..func_0202873c: pool manager over data_0219a84c.
 *
 * These functions share a file because the pool header is defined here, with
 * an initialiser. mwcc 2.0 then reads its fields through the section (.bss+0)
 * and forms its address through the symbol, so each function holds two pool
 * words for one address. An extern or tentative declaration merges them.
 */
typedef struct { int active; char rest[0x198]; } Entry;
typedef struct { Entry *entries; int count; } Pool;
extern void Fill32(int value, void *dest, unsigned int size);
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(void *p);
extern int func_020287b0(Entry *o);extern int func_02021150(int arg0);
extern void func_0201d56c(int a, int b);
extern void func_0201e78c(void);
extern void func_02005be0(int a);
extern void func_02005c44(int a);
extern void func_02005c84(int a);
extern void func_02005e04(int a);

Pool data_0219a84c = {0};

int func_02028568(int count)
{
    Pool *pool = &data_0219a84c;
    Fill32(0, pool, sizeof(Pool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(Entry);
        pool->entries = Task_PostLocked(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    if (func_02021150(0) != 0) {
        unsigned int *reg0 = (unsigned int *)0x4000000;
        unsigned int *reg1 = (unsigned int *)0x4001000;
        unsigned int mask = 0xffcfffef;
        *reg0 = (*reg0 & mask) | 0x10 | 0x200000;
        *reg1 = (*reg1 & mask) | 0x10 | 0x200000;
        func_0201d56c(4, 2);
        func_0201d56c(9, 2);
        func_0201e78c();
        func_02005be0(1);
        func_02005be0(2);
    }
    return 1;
}

int func_0202864c(void)
{
    Pool *pool = &data_0219a84c;
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].active != 0) func_020287b0(&pool->entries[i]);
    }
    if (pool->entries != 0) {
        Task_InvokeLocked(pool->entries);
        pool->entries = 0;
    }
    if (func_02021150(0) != 0) {
        func_02005c84(1);
        func_02005c84(2);
        func_02005e04(1);
        func_02005e04(2);
        func_02005c44(1);
        func_02005c44(2);
    }
    return 1;
}

int func_02028700(void)
{
    if (func_02021150(0)) {
        func_02005e04(1);
        func_02005e04(2);
        func_02005c84(1);
        func_02005c84(2);
    }
    return 1;
}

Entry *func_0202873c(int value)
{
    Pool *pool = &data_0219a84c;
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
