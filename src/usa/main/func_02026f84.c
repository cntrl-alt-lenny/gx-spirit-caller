/* func_02026f84..func_0202707c: pool manager over data_0219a844.
 *
 * These functions share a file because the pool header is defined here, with
 * an initialiser. mwcc 2.0 then reads its fields through the section (.bss+0)
 * and forms its address through the symbol, so each function holds two pool
 * words for one address. An extern or tentative declaration merges them.
 */
typedef struct { int active; char rest[0xdc]; } Entry;
typedef struct { Entry *entries; int count; } Pool;
extern void Fill32(int value, void *dest, unsigned int size);
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(void *p);
extern int func_020270f0(Entry *o);
Pool data_0219a844 = {0};

int func_02026f84(int count)
{
    Pool *pool = &data_0219a844;
    Fill32(0, pool, sizeof(Pool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(Entry);
        pool->entries = Task_PostLocked(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    return 1;
}

int func_02026ff4(void)
{
    Pool *pool = &data_0219a844;
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].active != 0) func_020270f0(&pool->entries[i]);
    }
    if (pool->entries != 0) {
        Task_InvokeLocked(pool->entries);
        pool->entries = 0;
    }
    *(unsigned short *)0x05000000 = 0;
    *(unsigned short *)0x05000400 = 0;
    return 1;
}

Entry *func_0202707c(int value)
{
    Pool *pool = &data_0219a844;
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
