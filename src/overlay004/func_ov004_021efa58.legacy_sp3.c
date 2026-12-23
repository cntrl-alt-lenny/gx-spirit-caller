extern void (*data_ov004_02293bc0)(void);

void func_ov004_021efa58(void (*callback)(void)) {
    data_ov004_02293bc0 = callback;
}
