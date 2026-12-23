typedef struct {
    char pad[0x810];
    unsigned short stride;
} Grid;

typedef struct {
    unsigned short row;
    unsigned short mask;
    char data[1];
} Entry;

extern int WmGetSharedDataAddress(Grid *g, int a1, int a2, int bits);

int WM_GetSharedDataAddress(Grid *g, Entry *e, int bits) {
    unsigned short mask = e->mask;
    int bit = 1 << bits;
    unsigned short row = e->row;

    if (g == 0) return 0;
    if (e == 0) return 0;
    if ((row & bit) == 0) return 0;
    if ((mask & bit) == 0) return 0;
    return WmGetSharedDataAddress(g, row, (int)e->data, bits);
}
