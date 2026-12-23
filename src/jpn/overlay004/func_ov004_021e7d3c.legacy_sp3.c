#include "ov004_wifi.h"

typedef struct {
    unsigned int kind;
    unsigned int size;
    unsigned char pad8[8];
    unsigned char body[1];
} Block;

MessageFile *func_ov004_021e7d3c(const char *name) {
    u32 size;
    MessageFile *entry;
    Block *block;

    entry = func_ov004_021fe6b4(data_ov004_022938f0->pool);
    entry->file = func_ov004_021fdb14(name, &size, 4);
    block = (Block *)(entry->file + 0x20);
    entry->offsets = (int *)block->body;
    entry->texts = (unsigned char *)block + block->size + 8;
    return entry;
}
