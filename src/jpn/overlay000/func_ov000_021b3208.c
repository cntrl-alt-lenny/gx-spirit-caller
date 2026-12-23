struct OffsetTable {
    unsigned int *offsets;
    char *base;
};

extern struct OffsetTable data_ov000_021c9c78;

char *func_ov000_021b3208(int index) {
    return data_ov000_021c9c78.base + data_ov000_021c9c78.offsets[index - 1];
}
