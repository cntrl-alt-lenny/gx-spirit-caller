/* DwcMatch_ResetMatch: context initializer/reset, gated by mode. Common fields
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

#include <nitro/mi.h>

extern void *DwcMatch_GetWork(void);
extern void DwcMatch_SetState(int state);
extern int Dwc_GetRandomValue(int limit);

void DwcMatch_ResetMatch(int mode) {
    *(char *)((char *)DwcMatch_GetWork() + 0xc) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x17c) = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x100 + 0x7e) = (short)Dwc_GetRandomValue(0x10000);
    *(int *)((char *)DwcMatch_GetWork() + 0x180) = 0;
    {
        char *p = (char *)DwcMatch_GetWork();
        *(int *)(p + 0x184) = 0;
        *(int *)(p + 0x188) = 0;
    }
    {
        char *p = (char *)DwcMatch_GetWork();
        *(int *)(p + 0x18c) = 0;
        *(int *)(p + 0x190) = 0;
    }
    *(char *)((char *)DwcMatch_GetWork() + 0x1a4) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a9) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1aa) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1ab) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1ac) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a7) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a8) = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x100 + 0xb2) = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x100 + 0xb4) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x1b8) = 0;
    {
        char *p = (char *)DwcMatch_GetWork();
        *(int *)(p + 0x1e0) = 0;
        *(int *)(p + 0x1e4) = 0;
    }
    {
        char *p = (char *)DwcMatch_GetWork();
        *(int *)(p + 0x1f0) = 0;
        *(int *)(p + 0x1f4) = 0;
    }
    Fill32(0, (char *)DwcMatch_GetWork() + 0x3cc, 0x98);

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
    *(int *)((char *)DwcMatch_GetWork() + 0x20) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0xe8) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a5) = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x100 + 0xb0) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x1bc) = 0;
    {
        char *p = (char *)DwcMatch_GetWork();
        *(int *)(p + 0x1c0) = 0;
        *(int *)(p + 0x1c4) = 0;
    }
    *(int *)((char *)DwcMatch_GetWork() + 0x1c8) = 0;
    {
        char *p = (char *)DwcMatch_GetWork();
        *(int *)(p + 0x1cc) = 0;
        *(int *)(p + 0x1d0) = 0;
    }
    *(int *)((char *)DwcMatch_GetWork() + 0x1d4) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x204) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x208) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x2f0) = 0;
    Fill32(0, (char *)DwcMatch_GetWork() + 0x24, 0x80);
    MIi_CpuClear16(0, (char *)DwcMatch_GetWork() + 0xa4, 0x40);
    Fill32(0, (char *)DwcMatch_GetWork() + 0xf4, 0x80);
    Fill32(0, (char *)DwcMatch_GetWork() + 0x194, 0xc);
    Fill32(0, (char *)DwcMatch_GetWork() + 0x210, 0x80);
    MIi_CpuClear16(0, (char *)DwcMatch_GetWork() + 0x290, 0x40);
    MI_CpuFill8((char *)DwcMatch_GetWork() + 0x2d0, 0, 0x20);
    Fill32(0, (char *)DwcMatch_GetWork() + 0x348, 0x84);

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
    *(int *)((char *)DwcMatch_GetWork() + 0x20c) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1a6) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1ae) = 0;
    *(char *)((char *)DwcMatch_GetWork() + 0x1ad) = 0;
    {
        char *p = (char *)DwcMatch_GetWork();
        *(int *)(p + 0x1f8) = 0;
        *(int *)(p + 0x1fc) = 0;
    }
    *(int *)((char *)DwcMatch_GetWork() + 0x46c) = 0;
    *(int *)((char *)DwcMatch_GetWork() + 0x470) = 0;
}
