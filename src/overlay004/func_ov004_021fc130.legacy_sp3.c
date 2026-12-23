extern int func_0209e4f8(void);
extern int func_ov004_021fc02c(void (*callback)(), int channel);
extern void func_ov004_021fc054();
extern void func_ov004_021fcc10(int value);
extern void func_ov004_021fcc30(int state);

int func_ov004_021fc130(unsigned short channel) {
    int mask = func_0209e4f8();

    if (mask == 0x8000) {
        func_ov004_021fcc10(3);
        func_ov004_021fcc30(9);
        return 3;
    }
    if (mask == 0) {
        func_ov004_021fcc10(0x16);
        func_ov004_021fcc30(9);
        return 0x18;
    }
    while (!((1 << (channel - 1)) & mask)) {
        channel++;
        if (channel > 0x10) {
            return 0x18;
        }
    }
    return (unsigned short)func_ov004_021fc02c(func_ov004_021fc054, channel);
}
