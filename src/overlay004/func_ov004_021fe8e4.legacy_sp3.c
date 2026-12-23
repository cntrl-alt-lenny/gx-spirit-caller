extern void *data_ov004_02293c78[];
extern void *func_ov004_021fdd74(int id, int *size, int align);

void func_ov004_021fe8e4(int slot, int id) {
    int size;

    data_ov004_02293c78[slot] = func_ov004_021fdd74(id, &size, 4);
}
