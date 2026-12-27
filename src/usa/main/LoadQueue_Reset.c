typedef struct {
    char pad[0x38];
    void *data;
} Entry;

typedef struct {
    char pad0[0x12b4];
    Entry entries[0x90];
    short end, start;
} Block;

extern Block gScriptShared;
extern void Task_Invoke(void *block);

int LoadQueue_Reset(void) {
    Block *block = &gScriptShared;
    Entry *e;
    short index = gScriptShared.start;

    if (index != gScriptShared.end) {
        do {
            e = &block->entries[index];
            if (e->data != 0) {
                Task_Invoke(e->data);
                e->data = 0;
            }
            block->end++;
            if (block->end >= 0x90) {
                block->end = 0;
            }
            index = block->start;
        } while (index != block->end);
    }
    return 1;
}
