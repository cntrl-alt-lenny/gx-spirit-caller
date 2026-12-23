typedef struct {
    unsigned *script;
    int timer;
    char pad[0x60];
} Entry;
typedef struct {
    char pad0[0x1048];
    Entry entries[1];
    int count;
} Block;
extern Block data_02197434;
/* Fill32 is implemented in assembly and uses r0-r2. */
extern void Fill32(int value, void *dest, int size);
Entry *func_02021c30(unsigned *script) {
    Block *base;
    Block *p;
    int i;
    int count;
    Entry *entries;
    Entry *entry;
    count = data_02197434.count;
    base = &data_02197434;
    i = 0;
    if (count > 0) {
        p = base;
        do {
            if (p->entries[0].script == 0) break;
            i++;
            p = (Block *)((Entry *)p + 1);
        } while (i < count);
    }
    if (i >= count) return 0;
    entries = base->entries;
    entry = &entries[i];
    Fill32(0, entry, sizeof(Entry));
    entries[i].script = script;
    entry->timer = 0;
    return entry;
}
