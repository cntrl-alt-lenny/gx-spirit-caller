#include <nitro/mi.h>

extern void *func_020498f0(void);
extern void func_02049900(void *p);
extern void func_020498dc(int x);
extern void func_0204b370(void);
extern void func_0204f3c0(int mode);
extern unsigned char data_0219dc8c[];

void func_020517a0(void *p, int a, int b, int c, int d, int e, int f, int g) {
    func_02049900(p);
    *(int *)((char *)func_020498f0() + 0) = a;
    *(int *)((char *)func_020498f0() + 4) = b;
    *(int *)((char *)func_020498f0() + 8) = c;
    *(int *)((char *)func_020498f0() + 0x10) = 0;
    *(int *)((char *)func_020498f0() + 0x1c) = 0;
    *(short *)((char *)func_020498f0() + 0x1a) = 0;
    *(int *)((char *)func_020498f0() + 0xe4) = 0;
    func_020498dc(0);
    *(char *)((char *)func_020498f0() + 0xf) = 0;
    *(char *)((char *)func_020498f0() + 0x19) = 0;
    *(char *)((char *)func_020498f0() + 0x1af) = 0;
    *(short *)((char *)func_020498f0() + 0x1b6) = 0;
    *(int *)((char *)func_020498f0() + 0x1dc) = 0;
    *(int *)((char *)func_020498f0() + 0x200) = 0;
    *(int *)((char *)func_020498f0() + 0x2f4) = d;
    *(int *)((char *)func_020498f0() + 0x2f8) = e;
    *(int *)((char *)func_020498f0() + 0x2fc) = f;
    *(int *)((char *)func_020498f0() + 0x300) = g;
    MI_CpuFill8((char *)func_020498f0() + 0x304, 0, 0x40);
    *(int *)((char *)func_020498f0() + 0x344) = 0;
    *(int *)((char *)func_020498f0() + 0x464) = 0;
    *(int *)((char *)func_020498f0() + 0x468) = 0;
    *(int *)((char *)func_020498f0() + 0x474) = 0;
    *(int *)((char *)func_020498f0() + 0x478) = 0;
    *(int *)((char *)func_020498f0() + 0x47c) = 0;
    *(int *)((char *)func_020498f0() + 0x480) = 0;
    func_0204b370();
    data_0219dc8c[0] = 0;
    data_0219dc8c[1] = 0;
    *(short *)(data_0219dc8c + 2) = 0;
    func_0204f3c0(0);
}
