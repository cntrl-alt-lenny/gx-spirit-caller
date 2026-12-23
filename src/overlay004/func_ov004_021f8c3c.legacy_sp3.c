typedef struct Work {
    char pad0[0x90];
    int f90;
    void *f94;
    int f98;
} Work;

extern Work *data_ov004_02293c34;
extern char data_ov004_0220b0b4[];

extern void *func_ov004_021ff9a0(int size, int align);
extern void *func_ov004_021fdd74(char *name, int *size, int align);
extern void func_0208725c(void);
extern void func_02089418(void *p, char *base);
extern int func_0208a5e4(int arg);
extern void func_02087ec8(int *p);
extern void func_ov004_021f8b78(void);
extern int func_ov004_02200b60(int a, void (*fn)(void), int b, int c);

void func_ov004_021f8c3c(void)
{
    int size;

    data_ov004_02293c34 = func_ov004_021ff9a0(0x9c, 4);
    data_ov004_02293c34->f94 = func_ov004_021fdd74(data_ov004_0220b0b4, &size, 0x20);
    func_0208725c();
    func_02089418(data_ov004_02293c34, data_ov004_02293c34->f94);
    func_0208a5e4(0);
    func_02087ec8(&data_ov004_02293c34->f90);
    data_ov004_02293c34->f98 = func_ov004_02200b60(0, func_ov004_021f8b78, 0, 0xc8);
}
