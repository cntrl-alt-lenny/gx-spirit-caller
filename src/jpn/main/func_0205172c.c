#include "../game/match_record.h"

extern void func_0204988c(void *p);
extern void DwcMatch_SetState(int x);
extern void MI_CpuFill8(void *p, int b, int c);
extern void func_0204b2fc(void);
extern void func_0204f34c(int mode);
extern unsigned char data_0219dbac[];

void func_0205172c(void *p, int a, int b, int c, int d, int e, int f, int g) {
    func_0204988c(p);
    *(int *)((char *)DwcMatch_GetWork() + 0) = a;
    *(int *)((char *)DwcMatch_GetWork() + 4) = b;
    DwcMatch_GetWork()->unk8 = c;
    *(int *)((char *)DwcMatch_GetWork() + 0x10) = 0;
    DwcMatch_GetWork()->unk1c = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x1a) = 0;
    DwcMatch_GetWork()->unke4 = 0;
    DwcMatch_SetState(0);
    *(char *)((char *)DwcMatch_GetWork() + 0xf) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x19) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a7) = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x1ae) = 0;
    DwcMatch_GetWork()->unk1d4 = 0;
    DwcMatch_GetWork()->unk1f8 = 0;
    DwcMatch_GetWork()->unk2ec = d;
    DwcMatch_GetWork()->unk2f0 = e;
    DwcMatch_GetWork()->unk2f4 = f;
    DwcMatch_GetWork()->unk2f8 = g;
    MI_CpuFill8((char *)DwcMatch_GetWork() + 0x2fc, 0, 0x40);
    DwcMatch_GetWork()->unk33c = 0;
    DwcMatch_GetWork()->unk45c = 0;
    DwcMatch_GetWork()->unk460 = 0;
    DwcMatch_GetWork()->unk46c = 0;
    DwcMatch_GetWork()->unk470 = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x474) = 0;
    DwcMatch_GetWork()->unk478 = 0;
    func_0204b2fc();
    data_0219dbac[0] = 0;
    data_0219dbac[1] = 0;
    *(short *)(data_0219dbac + 2) = 0;
    func_0204f34c(0);
}
