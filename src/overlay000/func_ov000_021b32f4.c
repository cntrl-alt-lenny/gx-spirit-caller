struct OffsetTable {
    unsigned int *offsets;
    char *base;
};

extern struct OffsetTable data_ov000_021c9d58;

char *func_ov000_021b32f4(int index) {
    return data_ov000_021c9d58.base + data_ov000_021c9d58.offsets[index - 1];
}
