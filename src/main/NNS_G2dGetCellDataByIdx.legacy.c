typedef struct {
    unsigned short count, flags;
    char *cells;
} CellTable;

void *NNS_G2dGetCellDataByIdx(void *bank, unsigned index) {
    CellTable *table = bank;

    if (index >= table->count) {
        return 0;
    }
    if (table->flags & 1) {
        return table->cells + (index << 4);
    }
    return table->cells + (index << 3);
}
