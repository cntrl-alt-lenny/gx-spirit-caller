typedef struct {
    char pad[0xb0];
    int count;
} Tail;
typedef struct {
    unsigned *script;
    int timer;
    char pad[0x60];
} Entry;
extern Tail data_02198434;
extern char data_02197434[];
/* Fill32 is implemented in assembly and uses r0-r2. */
extern void Fill32(int value, void *dest, int size);
Entry *func_02021c30(unsigned *script) {
    char *base;
    char *p;
    int i;
    int count;
    Entry *entries;
    Entry *entry;
    count = data_02198434.count;
    base = data_02197434;
    i = 0;
    if (count > 0) {
        p = base;
        do {
            if (*(unsigned **)(p + 0x1048) == 0) break;
            i++;
            p += 0x68;
        } while (i < count);
    }
    if (i >= count) return 0;
    entries = (Entry *)(base + 0x1048);
    entry = &entries[i];
    Fill32(0, entry, 0x68);
    entries[i].script = script;
    entry->timer = 0;
    return entry;
}
