#include "../game/match_record.h"

extern void func_0204988c(void *p);
extern void func_02049868(int x);
extern void MI_CpuFill8(void *p, int b, int c);
extern void func_0204b2fc(void);
extern void func_0204f34c(int mode);
extern unsigned char data_0219dbac[];

void func_0205172c(void *p, int a, int b, int c, int d, int e, int f, int g) {
    func_0204988c(p);
    *(int *)((char *)func_0204987c() + 0) = a;
    *(int *)((char *)func_0204987c() + 4) = b;
    func_0204987c()->unk8 = c;
    *(int *)((char *)func_0204987c() + 0x10) = 0;
    func_0204987c()->unk1c = 0;
    *(short *)((char *)func_0204987c() + 0x1a) = 0;
    func_0204987c()->unke4 = 0;
    func_02049868(0);
    *(char *)((char *)func_0204987c() + 0xf) = 0;
    *(char *)((char *)func_0204987c() + 0x19) = 0;
    *(char *)((char *)func_0204987c() + 0x1a7) = 0;
    *(short *)((char *)func_0204987c() + 0x1ae) = 0;
    func_0204987c()->unk1d4 = 0;
    func_0204987c()->unk1f8 = 0;
    func_0204987c()->unk2ec = d;
    func_0204987c()->unk2f0 = e;
    func_0204987c()->unk2f4 = f;
    func_0204987c()->unk2f8 = g;
    MI_CpuFill8((char *)func_0204987c() + 0x2fc, 0, 0x40);
    func_0204987c()->unk33c = 0;
    func_0204987c()->unk45c = 0;
    func_0204987c()->unk460 = 0;
    func_0204987c()->unk46c = 0;
    func_0204987c()->unk470 = 0;
    *(int *)((char *)func_0204987c() + 0x474) = 0;
    func_0204987c()->unk478 = 0;
    func_0204b2fc();
    data_0219dbac[0] = 0;
    data_0219dbac[1] = 0;
    *(short *)(data_0219dbac + 2) = 0;
    func_0204f34c(0);
}
