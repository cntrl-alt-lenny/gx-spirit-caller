typedef struct {
    int stride;
    int count;
    int field8;
} T_020a5d74;

extern T_020a5d74 data_021a9848;

void func_020a5c80(int size) {
    int stride = size - 2;
    data_021a9848.stride = stride;
    data_021a9848.count = 0x1e / stride;
    data_021a9848.field8 = 0x1e;
}
