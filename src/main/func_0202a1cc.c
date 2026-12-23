/* func_0202a1cc..func_0202a27c: pool manager over data_0219a934.
 *
 * These functions share a file because the pool header is defined here, with
 * an initialiser. mwcc 2.0 then reads its fields through the section (.bss+0)
 * and forms its address through the symbol, so each function holds two pool
 * words for one address. An extern or tentative declaration merges them.
 */
typedef struct { int active; char rest[0xe8]; } Entry;
typedef struct { Entry *entries; int count; } Pool;
extern void Fill32(int value, void *dest, unsigned int size);
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(void *p);
extern void func_0202a998(void); extern void func_0202aa58(Entry *o);
Pool data_0219a934 = {0};

int func_0202a1cc(int count)
{
    Pool *pool = &data_0219a934;
    Fill32(0, pool, sizeof(Pool));
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(Entry);
        pool->entries = Task_PostLocked(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    func_0202a998();
    return 1;
}

int func_0202a240(void)
{
    Pool *pool = &data_0219a934;
    if (pool->entries != 0) {
        Task_InvokeLocked(pool->entries);
        pool->entries = 0;
    }
    func_0202a998();
    return 1;
}

Entry *func_0202a27c(int value)
{
    Pool *pool = &data_0219a934;
    Entry *slot;
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].active == 0) break;
    }
    if (i >= pool->count) return 0;
    slot = &pool->entries[i];
    Fill32(0, slot, sizeof(Entry));
    slot->active = value;
    func_0202aa58(slot);
    return slot;
}
