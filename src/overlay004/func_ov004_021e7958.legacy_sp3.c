extern void (*data_ov004_02293b3c)(void);

void func_ov004_021e7958(void (*callback)(void)) {
    data_ov004_02293b3c = callback;
}
