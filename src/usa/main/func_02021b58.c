typedef struct { int script; char pad4[0x64]; } Entry;
typedef struct {
    char pad0[0x1048];
    Entry entries[1];
    int count;
} Block;
extern Block gScriptShared;
extern void func_02021c68(void *e);

int func_02021b58(void) {
    Block *block = &gScriptShared;
    int i = 0;
    Entry *entry;
    if (gScriptShared.count > 0) {
        entry = block->entries;
        do {
            if (entry->script != 0) {
                func_02021c68(entry);
            }
            i++;
            entry++;
        } while (i < block->count);
    }
    return 1;
}
