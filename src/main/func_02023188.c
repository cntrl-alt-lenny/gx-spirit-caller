typedef struct { char pad[0x38]; void *data; } Entry;
typedef struct {
    char pad0[0x12b4];
    Entry entries[0x90];
    short end, start;
} Block;
extern Block data_02197434;
extern void Task_Invoke(void *p);

int func_02023188(void) {
    Block *block = &data_02197434;
    Entry *e;
    short index = data_02197434.start;

    if (index != data_02197434.end) {
        do {
            e = &block->entries[index];
            if (e->data != 0) {
                Task_Invoke(e->data);
                e->data = 0;
            }
            block->end++;
            if (block->end >= 0x90)
                block->end = 0;
            index = block->start;
        } while (index != block->end);
    }
    return 1;
}
