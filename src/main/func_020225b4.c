typedef struct {
    int id;
    int v[3];
} Item;
typedef struct {
    char pad0[0x48];
    Item items[256];
} Block;
extern Block data_02197434;

int func_020225b4(int idx, int *src, int n) {
    int i;
    Block *block = &data_02197434;
    if (data_02197434.items[idx].id < 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        block->items[idx].v[i] = src[i];
    }
    return 1;
}
