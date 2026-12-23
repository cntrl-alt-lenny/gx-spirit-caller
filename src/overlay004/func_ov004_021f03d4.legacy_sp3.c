struct Work {
    char pad[0x10];
    int base;
};

extern unsigned char data_ov004_02293bc4;
extern struct Work *data_ov004_02293bd4;
extern unsigned char data_ov004_022095e0[];
extern void func_ov004_021f7178(int base, int src, int dst);

void func_ov004_021f03d4(void) {
    int slot = data_ov004_022095e0[data_ov004_02293bc4 - 0xb];

    func_ov004_021f7178(data_ov004_02293bd4->base, slot, slot);
}
