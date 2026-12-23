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
    Entry *entries;
    Entry *entry;
    int i;
    base = &data_02197434;
    for (i = 0; i < base->count; i++) {
        if (base->entries[i].script == 0) break;
    }
    if (i >= base->count) return 0;
    entries = base->entries;
    entry = &entries[i];
    Fill32(0, entry, sizeof(Entry));
    entries[i].script = script;
    entry->timer = 0;
    return entry;
}
