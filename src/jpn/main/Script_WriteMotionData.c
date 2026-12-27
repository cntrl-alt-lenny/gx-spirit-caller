typedef struct {
    int id;
    int v[3];
} Item;

typedef struct {
    char pad0[0x48];
    Item items[256];
} Block;

extern Block gScriptShared;

int Script_WriteMotionData(int idx, int *src, int n) {
    int i;
    Block *block = &gScriptShared;

    if (gScriptShared.items[idx].id < 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        block->items[idx].v[i] = src[i];
    }
    return 1;
}
