typedef struct {
    int active;
    char rest[0x16c - sizeof(int)];
} Entry;

typedef struct {
    unsigned char *entries;
    int count;
} Pool;

extern int func_020245e8(void *entry);
extern void Task_InvokeLocked(void *entries);

static inline int entry_active(const unsigned char *base, int offset)
{
    const Entry *entry = (const Entry *)(base + offset);
    return entry->active;
}

/* As in func_02027048, keep the initial count lookup local to this
 * helper. MWCC 1.2/sp3 then emits both references to the same pool. */
static inline int pool_count(void)
{
    extern Pool data_0219a8ec;
    return data_0219a8ec.count;
}

int func_020244e8(void)
{
    extern Pool data_0219a8ec;
    int count = pool_count();
    Pool *pool = &data_0219a8ec;
    int offset;
    int i = 0;

    if (count > 0) {
        offset = 0;
        do {
            if (entry_active(pool->entries, offset)) {
                func_020245e8(pool->entries + offset);
            }
            i++;
            offset += sizeof(Entry);
        } while (i < pool->count);
    }

    if (pool->entries) {
        Task_InvokeLocked(pool->entries);
        pool->entries = 0;
    }
    return 1;
}
