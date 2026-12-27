typedef struct {
    int id;
    int v[3];
} Item;

typedef struct {
    char pad0[0x48];
    Item items[256];
} Block;

extern Block gScriptShared;

int Script_FreeMotionSlot(int index) {
    Block *block = &gScriptShared;
    if (gScriptShared.items[index].id < 0) {
        return 0;
    }
    block->items[index].id = -1;
    return 1;
}
