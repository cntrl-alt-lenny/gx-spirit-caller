/* Clear the block, set the item limit and mark all 256 items as free. */
#include <nitro/mi.h>

typedef struct { int id; int v[3]; } Item;
typedef struct {
    int unk0;
    unsigned flags;
    unsigned short values[32];
    Item items[256];
    char pad1048[0x68];
    int count;
    char pad10b4[0x23f4];
} Block;
Block gScriptShared = {0};
extern int gSharedState[];

int Script_InitShared(int count) {
    Block *block = &gScriptShared;
    int i;
    Fill32(0, block, sizeof(Block));
    block->count = count;
    block->flags = (unsigned short)gSharedState[14];
    for (i = 0; i < 256; i++) block->items[i].id = -1;
    return 1;
}
