extern void *data_ov004_0220a5f0[];
extern void *data_ov004_02293b14;
extern void *func_ov004_021e3b58(void *name);
extern void *func_ov004_021fdd74(void *name, int *size, int mode);
extern void func_02094550(void *src, void *dst, unsigned int count);
extern void func_ov004_021fdd38(void *first, ...);
extern void func_ov004_021e3de8(void *obj);
extern int func_ov004_02200b60(int a, void (*func)(void *), int c, int d);

void func_ov004_021e3e68(int index) {
    void *file;

    file = func_ov004_021fdd74(func_ov004_021e3b58(data_ov004_0220a5f0[index]), 0, 4);
    func_02094550(file, data_ov004_02293b14, 0xc0);
    func_ov004_021fdd38(file);
    func_ov004_02200b60(1, func_ov004_021e3de8, 0, 0x78);
}
