typedef struct {
    int stride;
    int count;
    int field8;
} T_020a5d74;

extern T_020a5d74 data_021a9928;

void func_020a5d74(int size) {
    int stride = size - 2;
    data_021a9928.stride = stride;
    data_021a9928.count = 0x1e / stride;
    data_021a9928.field8 = 0x1e;
}
