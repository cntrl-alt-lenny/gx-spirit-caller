typedef unsigned short u16;

typedef struct {
    int *offsets;
    char *base;
} Table;

u16 *func_ov004_021e7ec8(Table *table, int index, int column, int value) {
    u16 *row = (u16 *)(table->base + table->offsets[index & 0xffff]);
    if (column >= 0) {
        row[column] = value + 0x30;
    }
    return row;
}
