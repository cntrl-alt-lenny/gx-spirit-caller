extern unsigned char data_ov004_02293b84;
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021eb0f0(void);

void func_ov004_021eb03c(void) {
    data_ov004_02293b84++;
    if (data_ov004_02293b84 < 0x78) {
        return;
    }
    func_ov004_021e7958(func_ov004_021eb0f0);
}
