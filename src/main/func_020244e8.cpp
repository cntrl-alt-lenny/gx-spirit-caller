typedef struct {
    int active;
    char rest[0x16c - sizeof(int)];
} Entry;

typedef struct {
    Entry *entries;
    int count;
} Pool;

/* Both declarations name the same C object. Separate scopes let MWCC
 * retain the two pool words used for the initial count and the loop. */
namespace Initial {
    extern "C" Pool data_0219a8ec;
}

extern "C" Pool data_0219a8ec;
extern "C" int func_020245e8(void *);
extern "C" void Task_InvokeLocked(void *);

extern "C" int func_020244e8(void)
{
    int count = Initial::data_0219a8ec.count;
    Pool *pool = &data_0219a8ec;

    for (int i = 0; i < count; i++) {
        if (pool->entries[i].active) {
            func_020245e8(&pool->entries[i]);
        }
        count = pool->count;
    }

    if (pool->entries) {
        Task_InvokeLocked(pool->entries);
        pool->entries = 0;
    }
    return 1;
}
