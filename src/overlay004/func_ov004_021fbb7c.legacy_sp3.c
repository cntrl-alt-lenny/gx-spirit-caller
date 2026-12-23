typedef struct {
    char pad[0x810];
    unsigned short stride;
} Grid;

typedef struct {
    unsigned short row;
    unsigned short mask;
    char data[1];
} Entry;

typedef struct {
    char unk_0[0x13e0];
    char grid[0x1c00 - 0x13e0];
    char entry[4];
} Work_021fbb7c;

extern Work_021fbb7c *data_ov004_02293c68;
extern int func_0209f904(Grid *g, Entry *e, int bits);

int func_ov004_021fbb7c(int bits)
{
    return func_0209f904((Grid *)data_ov004_02293c68->grid, (Entry *)data_ov004_02293c68->entry, bits);
}
