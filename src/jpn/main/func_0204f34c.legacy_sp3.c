/* func_0204f34c: context initializer/reset, gated by mode. Common fields
 * are always zeroed first (each field re-fetches the singleton context
 * via DwcMatch_GetWork() fresh, matching the original's own redundant
 * per-store re-fetch — ground truth: DwcMatch_GetWork.c). mode==2 sets one
 * field from another context's byte and dispatches DwcMatch_SetState(1 or
 * 0xa) depending on two more context byte checks. Non-2 modes zero a
 * second common block plus a handful of Fill32/MIi_CpuClear16/
 * MI_CpuFill8 bulk-zero calls. mode==1 (checked after that second
 * block) dispatches DwcMatch_SetState(3 or 4) or returns bare depending on
 * a context byte; any other mode zeroes a final block and returns.
 */
#include "../game/match_record.h"

extern void DwcMatch_SetState(int mode);
extern int Dwc_GetRandomValue(int a);
extern void Fill32(int val, void *dest, unsigned int size);
extern void MIi_CpuClear16(int val, void *dest, unsigned int size);
extern void MI_CpuFill8(void *p, int b, int c);

void func_0204f34c(int mode) {
    *(char *)((char *)DwcMatch_GetWork() + 0xc) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x174) = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x100 + 0x76) = (short)Dwc_GetRandomValue(0x10000);
    DwcMatch_GetWork()->unk178 = 0;
    {
        MatchRecord *p = DwcMatch_GetWork();
        *(int *)((char *)p + 0x17c) = 0;
        *(int *)((char *)p + 0x180) = 0;
    }
    {
        MatchRecord *p = DwcMatch_GetWork();
        *(int *)((char *)p + 0x184) = 0;
        *(int *)((char *)p + 0x188) = 0;
    }
    *(char *)((char *)DwcMatch_GetWork() + 0x19c) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a1) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a2) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a3) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a4) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x19f) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a0) = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x100 + 0xaa) = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x100 + 0xac) = 0;
    DwcMatch_GetWork()->unk1b0 = 0;
    {
        MatchRecord *p = DwcMatch_GetWork();
        p->unk1d8 = 0;
        p->unk1dc = 0;
    }
    {
        MatchRecord *p = DwcMatch_GetWork();
        *(int *)((char *)p + 0x1e8) = 0;
        *(int *)((char *)p + 0x1ec) = 0;
    }
    Fill32(0, (char *)DwcMatch_GetWork() + 0x3c4, 0x98);

    if (mode == 2) {
        unsigned char *dst = (unsigned char *)DwcMatch_GetWork();
        unsigned char *src = (unsigned char *)DwcMatch_GetWork();
        dst[0x14] = src[0xd];
        if (((unsigned char *)DwcMatch_GetWork())[0x15] == 3) {
            DwcMatch_SetState(1);
            return;
        }
        if (((unsigned char *)DwcMatch_GetWork())[0x15] != 2) {
            return;
        }
        DwcMatch_SetState(0xa);
        return;
    }

    *(char *)((char *)DwcMatch_GetWork() + 0xd) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0xe) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x14) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x17) = 0;
    DwcMatch_GetWork()->unk20 = 0;
    DwcMatch_GetWork()->unke8 = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x19d) = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x100 + 0xa8) = 0;
    DwcMatch_GetWork()->unk1b4 = 0;
    {
        MatchRecord *p = DwcMatch_GetWork();
        *(int *)((char *)p + 0x1b8) = 0;
        *(int *)((char *)p + 0x1bc) = 0;
    }
    DwcMatch_GetWork()->unk1c0 = 0;
    {
        MatchRecord *p = DwcMatch_GetWork();
        *(int *)((char *)p + 0x1c4) = 0;
        *(int *)((char *)p + 0x1c8) = 0;
    }
    DwcMatch_GetWork()->unk1cc = 0;
    DwcMatch_GetWork()->unk1fc = 0;
    DwcMatch_GetWork()->unk200 = 0;
    DwcMatch_GetWork()->unk2e8 = 0;
    Fill32(0, (char *)DwcMatch_GetWork() + 0x24, 0x80);
    MIi_CpuClear16(0, (char *)DwcMatch_GetWork() + 0xa4, 0x40);
    Fill32(0, (char *)DwcMatch_GetWork() + 0xf4, 0x80);
    Fill32(0, (char *)DwcMatch_GetWork() + 0x18c, 0xc);
    Fill32(0, (char *)DwcMatch_GetWork() + 0x208, 0x80);
    MIi_CpuClear16(0, (char *)DwcMatch_GetWork() + 0x288, 0x40);
    MI_CpuFill8((char *)DwcMatch_GetWork() + 0x2c8, 0, 0x20);
    Fill32(0, (char *)DwcMatch_GetWork() + 0x340, 0x84);

    if (mode == 1) {
        if (((unsigned char *)DwcMatch_GetWork())[0x15] == 0) {
            DwcMatch_SetState(3);
            return;
        }
        if (((unsigned char *)DwcMatch_GetWork())[0x15] != 1) {
            return;
        }
        DwcMatch_SetState(4);
        return;
    }

    *(char *)((char *)DwcMatch_GetWork() + 0x15) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x16) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x18) = 0;
    DwcMatch_GetWork()->unk204 = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x19e) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a6) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a5) = 0;
    {
        MatchRecord *p = DwcMatch_GetWork();
        *(int *)((char *)p + 0x1f0) = 0;
        *(int *)((char *)p + 0x1f4) = 0;
    }
    *(int *)((char *)DwcMatch_GetWork() + 0x464) = 0;
    DwcMatch_GetWork()->unk468 = 0;
}
