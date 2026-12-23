extern int func_0208e038(void);
extern int func_0208e0e4(void);
extern void func_02094398(int unused0, int unused1, int unused2);
void func_ov017_021b601c(void) {
    unsigned short *a, *b;
    int i, j;
    a = (unsigned short *)(func_0208e038() + 0x3c0);
    b = (unsigned short *)(func_0208e0e4() + 0x3c0);
    for (i = 0; i < 9; i++) {
        func_02094398(0, (int)&a[i * 0x20], 0x18);
        func_02094398(0, (int)&b[i * 0x20], 0x18);
    }
    a = (unsigned short *)(func_0208e038() + 0xbd8);
    b = (unsigned short *)(func_0208e0e4() + 0xbd8);
    for (j = 0; j < 9; j++) {
        func_02094398(0, (int)&a[j * 0x20], 0x28);
        func_02094398(0, (int)&b[j * 0x20], 0x28);
    }
}
