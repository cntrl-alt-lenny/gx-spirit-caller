/* func_020243dc..func_02024520: pool manager over data_0219a80c.
 *
 * These functions share a file because the pool header is defined here, with
 * an initialiser. mwcc 2.0 then reads its fields through the section (.bss+0)
 * and forms its address through the symbol, so each function holds two pool
 * words for one address. An extern or tentative declaration merges them.
 *
 * SPLIT OBJECT: the real object is 0x38 bytes, 0x0219a80c-0x0219a844: this
 * header, the record at +8 (data_0219a814), three pairs of shorts at +0x28
 * (data_0219a834) and a counter at +0x34. So the clear of 0x38 bytes and the
 * write at +0x34 below reach past `Pool`, into the two units that follow it.
 * These functions also match with the whole object defined here, but
 * func_02026f24 then has to name it as data_0219a80c+0x28, and the reference
 * check rejects that against the original's data_0219a834.
 */
typedef struct { int active; char rest[0x168]; } Entry;
typedef struct { Entry *entries; int count; } Pool;
extern void Fill32(int value, void *dest, unsigned int size);
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(void *p);
typedef struct { int w[3]; } Blob020be754;
typedef struct {
    unsigned char byte0;
    char pad1[3];
    unsigned short half4;
    unsigned short half6;
    char pad8[0x14];
    int word1c;
} Work0219a8f4;
extern Blob020be754 data_020be660;
extern Work0219a8f4 data_0219a814;
extern void func_02026f24(void *a0, int a1, int a2, int a3);
extern int func_02024594(Entry *o);
Pool data_0219a80c = {0};

int func_020243dc(int count)
{
    Blob020be754 blob;
    Pool *pool = &data_0219a80c;
    Work0219a8f4 *work;

    blob = data_020be660;
    work = &data_0219a814;
    Fill32(0, pool, 0x38);   /* the whole split object */
    pool->count = count;
    if (pool->entries == 0) {
        int size = pool->count * sizeof(Entry);
        pool->entries = Task_PostLocked(size, 4, 0);
        Fill32(0, pool->entries, size);
    }
    work->byte0 = 5;
    work->half4 = 0x80;
    work->half6 = 0x80;
    work->word1c = 0;
    func_02026f24(&blob, 0, 0x80, 5);
    return 1;
}

int func_02024494(void)
{
    Pool *pool = &data_0219a80c;
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->entries[i].active != 0) func_02024594(&pool->entries[i]);
    }
    if (pool->entries != 0) {
        Task_InvokeLocked(pool->entries);
        pool->entries = 0;
    }
    return 1;
}

int func_02024508(void)
{
    *(unsigned short *)((char *)&data_0219a80c + 0x34) = 0;   /* the counter */
    return 1;
}

Entry *func_02024520(int value)
{
    Pool *pool = &data_0219a80c;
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
