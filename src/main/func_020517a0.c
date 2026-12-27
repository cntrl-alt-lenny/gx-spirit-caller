#include <nitro/mi.h>

extern void *DwcMatch_GetWork(void);
extern void func_02049900(void *p);
extern void DwcMatch_SetState(int state);
extern void func_0204b370(void);
extern void DwcMatch_ResetMatch(int mode);
extern unsigned char data_0219dc8c[];

void func_020517a0(void *p, int a, int b, int c, int d, int e, int f, int g) {
    func_02049900(p);
    *(int *)((char *)DwcMatch_GetWork() + 0) = a;
    *(int *)((char *)DwcMatch_GetWork() + 4) = b;
    *(int *)((char *)DwcMatch_GetWork() + 8) = c;
    *(int *)((char *)DwcMatch_GetWork() + 0x10) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x1c) = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x1a) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0xe4) = 0;
    DwcMatch_SetState(0);
    *(char *)((char *)DwcMatch_GetWork() + 0xf) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x19) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1af) = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x1b6) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x1dc) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x200) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x2f4) = d;
    *(int *)((char *)DwcMatch_GetWork() + 0x2f8) = e;
    *(int *)((char *)DwcMatch_GetWork() + 0x2fc) = f;
    *(int *)((char *)DwcMatch_GetWork() + 0x300) = g;
    MI_CpuFill8((char *)DwcMatch_GetWork() + 0x304, 0, 0x40);
    *(int *)((char *)DwcMatch_GetWork() + 0x344) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x464) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x468) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x474) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x478) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x47c) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x480) = 0;
    func_0204b370();
    data_0219dc8c[0] = 0;
    data_0219dc8c[1] = 0;
    *(short *)(data_0219dc8c + 2) = 0;
    DwcMatch_ResetMatch(0);
}
