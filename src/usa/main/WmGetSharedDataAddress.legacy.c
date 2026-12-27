typedef struct {
    char pad[0x810];
    unsigned short stride;
} Grid;

extern int func_020a66a4(int v);

void *WmGetSharedDataAddress(Grid *grid, int mask, char *data, int bits) {
    return grid->stride * func_020a66a4(mask & ((1 << bits) - 1)) + data;
}
