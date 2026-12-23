typedef struct {
    unsigned char pad0[0x60];
    void *pool;
} Work;

typedef struct {
    unsigned int kind;
    unsigned int size;
    unsigned char pad8[8];
    unsigned char body[1];
} Block;

typedef struct {
    unsigned char *body;
    unsigned char *next;
    unsigned char *file;
} Entry;

extern Work *data_ov004_02293b50;
extern void *func_ov004_021fe914(void *pool);
extern void *func_ov004_021fdd74(char *name, int *size, int mode);

Entry *func_ov004_021e7f50(char *name) {
    int size;
    Entry *entry;
    Block *block;

    entry = func_ov004_021fe914(data_ov004_02293b50->pool);
    entry->file = func_ov004_021fdd74(name, &size, 4);
    block = (Block *)(entry->file + 0x20);
    entry->body = block->body;
    entry->next = (unsigned char *)block + block->size + 8;
    return entry;
}
