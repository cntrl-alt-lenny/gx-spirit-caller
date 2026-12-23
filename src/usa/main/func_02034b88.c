typedef struct {
    char           _pad[0x12];
    unsigned short flags;
} info_02034bd8_t;

extern info_02034bd8_t data_0219b200;
extern void func_02034adc(void);
extern void func_02036540(unsigned int addr, int size);
extern int func_020372d8(int a);

void func_02034b88(int a) {
    if (!(data_0219b200.flags & 0x8000)) {
        return;
    }
    if (a != 0 || func_020372d8(0) == 0) {
        func_02034adc();
        return;
    }
    func_02036540(0x08f00004, 0x10);
    data_0219b200.flags |= 0x2000;
}
