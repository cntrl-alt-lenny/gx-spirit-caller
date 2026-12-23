typedef void (*LoadFunc)(const void *src, unsigned long offset, unsigned long size);

extern const char data_ov004_0220a640[];
extern const char *data_ov004_0220a5f0[];
extern void *data_ov004_02293b14;

extern void func_0208f8b8(const void *src, unsigned long offset, unsigned long size);
extern void func_0208fbf8(const void *src, unsigned long offset, unsigned long size);
extern void func_ov004_021e3b10(const char *path, LoadFunc load);
extern int func_ov004_021e78b8(void);
extern void *func_ov004_021ff9a0(int size, int align);

void func_ov004_021e3ed8(void) {
    data_ov004_02293b14 = func_ov004_021ff9a0(0xc0, 4);
    func_ov004_021e3b10(data_ov004_0220a640, func_0208f8b8);

    switch (func_ov004_021e78b8()) {
    case 0:
        func_ov004_021e3b10(data_ov004_0220a5f0[0], func_0208fbf8);
        break;
    case 1:
        func_ov004_021e3b10(data_ov004_0220a5f0[1], func_0208fbf8);
        break;
    }
}
