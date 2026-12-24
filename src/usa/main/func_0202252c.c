typedef struct {
    int id;
    int v[3];
} Item;
typedef struct {
    char pad0[0x48];
    Item items[256];
} Block;
extern Block gScriptShared;

int func_0202252c(int i) {
    Block *block = &gScriptShared;
    if (gScriptShared.items[i].id < 0) {
        return 0;
    }
    block->items[i].id = -1;
    return 1;
}
