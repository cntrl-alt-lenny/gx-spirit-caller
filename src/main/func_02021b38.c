/* Clear the block, set the item limit and mark all 256 items as free. */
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
Block data_02197434 = {0};
extern int data_021040ac[];
extern void Fill32(int value, void *dest, int size);

int func_02021b38(int count) {
    Block *block = &data_02197434;
    int i;
    Fill32(0, block, sizeof(Block));
    block->count = count;
    block->flags = (unsigned short)data_021040ac[14];
    for (i = 0; i < 256; i++) block->items[i].id = -1;
    return 1;
}
