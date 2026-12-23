typedef unsigned short u16;
extern void func_0208caa0(void);
extern int func_02090780(void);
extern void func_02093b08(void);
extern void func_02093fb8(int channel, void *dst, int value, unsigned int size);
/* The assembly-only definition has no C parameters; its ABI takes three. */
extern void Fill32();
extern u16 data_021a621c;
extern int data_021023bc;

void func_0208c91c(void)
{
    int result;
    *(volatile u16 *)0x04000304 |= 0x8000;
    *(volatile u16 *)0x04000304 = (*(volatile u16 *)0x04000304 & 0xfffffdf1) | 0x20e;
    *(volatile u16 *)0x04000304 |= 1;
    func_0208caa0();
    while (data_021a621c == 0) {
        result = func_02090780();
        if (result == -3) func_02093b08();
        data_021a621c = result;
    }
    *(volatile u16 *)0x04000004 = 0;
    *(volatile unsigned int *)0x04000000 = 0;
    if (data_021023bc != -1) {
        func_02093fb8(data_021023bc, (void *)0x04000008, 0, 0x60);
        *(volatile u16 *)0x0400006c = 0;
        func_02093fb8(data_021023bc, (void *)0x04001000, 0, 0x70);
    } else {
        Fill32(0, (void *)0x04000008, 0x60);
        *(volatile u16 *)0x0400006c = 0;
        Fill32(0, (void *)0x04001000, 0x70);
    }
    *(volatile u16 *)0x04000020 = 0x100;
    *(volatile u16 *)0x04000026 = 0x100;
    *(volatile u16 *)0x04000030 = 0x100;
    *(volatile u16 *)0x04000036 = 0x100;
    *(volatile u16 *)0x04001020 = 0x100;
    *(volatile u16 *)0x04001026 = 0x100;
    *(volatile u16 *)0x04001030 = 0x100;
    *(volatile u16 *)0x04001036 = 0x100;
}
