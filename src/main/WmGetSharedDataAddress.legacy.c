typedef struct {
    char pad[0x810];
    unsigned short stride;
} Grid;

extern unsigned char Math_CountSetBits(unsigned int bits);

void *WmGetSharedDataAddress(Grid *grid, int mask, char *data, int bits) {
    return grid->stride * Math_CountSetBits(mask & ((1 << bits) - 1)) + data;
}
