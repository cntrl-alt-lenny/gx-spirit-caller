extern void func_ov004_021fe484(void *p);
extern void **data_ov004_02293b10;

void func_ov004_021e3bb8(void) {
    int i;
    for (i = 0; i < 4; i++) {
        if (data_ov004_02293b10[i] != 0) {
            func_ov004_021fe484(data_ov004_02293b10[i]);
            data_ov004_02293b10[i] = 0;
        }
    }
}
