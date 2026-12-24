typedef struct {
    int id;
    int v[3];
} Item;
typedef struct {
    char pad0[0x48];
    Item items[256];
} Block;
extern Block gScriptShared;

int *func_020225b4(int i, int *id)
{
    Block *block = &gScriptShared;
    if (gScriptShared.items[i].id < 0)
        return 0;
    if (id != 0) {
        *id = block->items[i].id;
    }
    return block->items[i].v;
}
