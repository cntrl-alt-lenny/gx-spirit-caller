typedef struct {
    int id;
    int v[3];
} Item;
typedef struct {
    char pad0[0x48];
    Item items[256];
} Block;
extern Block data_02197434;

int func_02022580(int i) {
    Block *block = &data_02197434;
    if (data_02197434.items[i].id < 0) {
        return 0;
    }
    block->items[i].id = -1;
    return 1;
}
