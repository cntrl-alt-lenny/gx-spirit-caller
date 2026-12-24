typedef struct { int script; char pad4[0x64]; } Entry;
typedef struct {
    char pad0[0x1048];
    Entry entries[1];
    int count;
} Block;
extern Block gScriptShared;
extern int func_02021cbc(void *e);

int func_02021bac(void) {
    Block *block = &gScriptShared;
    int i = 0;
    Entry *entry;
    if (gScriptShared.count > 0) {
        entry = block->entries;
        do {
            if (entry->script != 0) {
                func_02021cbc(entry);
            }
            i++;
            entry++;
        } while (i < block->count);
    }
    return 1;
}
