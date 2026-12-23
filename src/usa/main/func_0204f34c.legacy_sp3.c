/* func_0204f34c: context initializer/reset, gated by mode. Common fields
 * are always zeroed first (each field re-fetches the singleton context
 * via func_0204987c() fresh, matching the original's own redundant
 * per-store re-fetch — ground truth: func_0204987c.c). mode==2 sets one
 * field from another context's byte and dispatches func_02049868(1 or
 * 0xa) depending on two more context byte checks. Non-2 modes zero a
 * second common block plus a handful of Fill32/MIi_CpuClear16/
 * MI_CpuFill8 bulk-zero calls. mode==1 (checked after that second
 * block) dispatches func_02049868(3 or 4) or returns bare depending on
 * a context byte; any other mode zeroes a final block and returns.
 */
#include "../game/match_record.h"

extern void func_02049868(int mode);
extern int func_02045948(int a);
extern void Fill32(int val, void *dest, unsigned int size);
extern void MIi_CpuClear16(int val, void *dest, unsigned int size);
extern void MI_CpuFill8(void *p, int b, int c);

void func_0204f34c(int mode) {
    *(char *)((char *)func_0204987c() + 0xc) = 0;
    *(char *)((char *)func_0204987c() + 0x174) = 0;
    *(short *)((char *)func_0204987c() + 0x100 + 0x76) = (short)func_02045948(0x10000);
    func_0204987c()->unk178 = 0;
    {
        MatchRecord *p = func_0204987c();
        *(int *)((char *)p + 0x17c) = 0;
        *(int *)((char *)p + 0x180) = 0;
    }
    {
        MatchRecord *p = func_0204987c();
        *(int *)((char *)p + 0x184) = 0;
        *(int *)((char *)p + 0x188) = 0;
    }
    *(char *)((char *)func_0204987c() + 0x19c) = 0;
    *(char *)((char *)func_0204987c() + 0x1a1) = 0;
    *(char *)((char *)func_0204987c() + 0x1a2) = 0;
    *(char *)((char *)func_0204987c() + 0x1a3) = 0;
    *(char *)((char *)func_0204987c() + 0x1a4) = 0;
    *(char *)((char *)func_0204987c() + 0x19f) = 0;
    *(char *)((char *)func_0204987c() + 0x1a0) = 0;
    *(short *)((char *)func_0204987c() + 0x100 + 0xaa) = 0;
    *(short *)((char *)func_0204987c() + 0x100 + 0xac) = 0;
    func_0204987c()->unk1b0 = 0;
    {
        MatchRecord *p = func_0204987c();
        p->unk1d8 = 0;
        p->unk1dc = 0;
    }
    {
        MatchRecord *p = func_0204987c();
        *(int *)((char *)p + 0x1e8) = 0;
        *(int *)((char *)p + 0x1ec) = 0;
    }
    Fill32(0, (char *)func_0204987c() + 0x3c4, 0x98);

    if (mode == 2) {
        unsigned char *dst = (unsigned char *)func_0204987c();
        unsigned char *src = (unsigned char *)func_0204987c();
        dst[0x14] = src[0xd];
        if (((unsigned char *)func_0204987c())[0x15] == 3) {
            func_02049868(1);
            return;
        }
        if (((unsigned char *)func_0204987c())[0x15] != 2) {
            return;
        }
        func_02049868(0xa);
        return;
    }

    *(char *)((char *)func_0204987c() + 0xd) = 0;
    *(char *)((char *)func_0204987c() + 0xe) = 0;
    *(char *)((char *)func_0204987c() + 0x14) = 0;
    *(char *)((char *)func_0204987c() + 0x17) = 0;
    func_0204987c()->unk20 = 0;
    func_0204987c()->unke8 = 0;
    *(char *)((char *)func_0204987c() + 0x19d) = 0;
    *(short *)((char *)func_0204987c() + 0x100 + 0xa8) = 0;
    func_0204987c()->unk1b4 = 0;
    {
        MatchRecord *p = func_0204987c();
        *(int *)((char *)p + 0x1b8) = 0;
        *(int *)((char *)p + 0x1bc) = 0;
    }
    func_0204987c()->unk1c0 = 0;
    {
        MatchRecord *p = func_0204987c();
        *(int *)((char *)p + 0x1c4) = 0;
        *(int *)((char *)p + 0x1c8) = 0;
    }
    func_0204987c()->unk1cc = 0;
    func_0204987c()->unk1fc = 0;
    func_0204987c()->unk200 = 0;
    func_0204987c()->unk2e8 = 0;
    Fill32(0, (char *)func_0204987c() + 0x24, 0x80);
    MIi_CpuClear16(0, (char *)func_0204987c() + 0xa4, 0x40);
    Fill32(0, (char *)func_0204987c() + 0xf4, 0x80);
    Fill32(0, (char *)func_0204987c() + 0x18c, 0xc);
    Fill32(0, (char *)func_0204987c() + 0x208, 0x80);
    MIi_CpuClear16(0, (char *)func_0204987c() + 0x288, 0x40);
    MI_CpuFill8((char *)func_0204987c() + 0x2c8, 0, 0x20);
    Fill32(0, (char *)func_0204987c() + 0x340, 0x84);

    if (mode == 1) {
        if (((unsigned char *)func_0204987c())[0x15] == 0) {
            func_02049868(3);
            return;
        }
        if (((unsigned char *)func_0204987c())[0x15] != 1) {
            return;
        }
        func_02049868(4);
        return;
    }

    *(char *)((char *)func_0204987c() + 0x15) = 0;
    *(char *)((char *)func_0204987c() + 0x16) = 0;
    *(char *)((char *)func_0204987c() + 0x18) = 0;
    func_0204987c()->unk204 = 0;
    *(char *)((char *)func_0204987c() + 0x19e) = 0;
    *(char *)((char *)func_0204987c() + 0x1a6) = 0;
    *(char *)((char *)func_0204987c() + 0x1a5) = 0;
    {
        MatchRecord *p = func_0204987c();
        *(int *)((char *)p + 0x1f0) = 0;
        *(int *)((char *)p + 0x1f4) = 0;
    }
    *(int *)((char *)func_0204987c() + 0x464) = 0;
    func_0204987c()->unk468 = 0;
}
