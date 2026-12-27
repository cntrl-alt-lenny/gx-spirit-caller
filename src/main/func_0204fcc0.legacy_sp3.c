#include <nitro/os_time.h>

extern int func_020469b4(void);
extern void *DwcMatch_GetWork(void);
extern void DwcMatch_SetState(int state);
extern int func_0204be40(void);
extern void func_0204bf44(int action);
extern void DwcMatch_Fail(int kind, int detail);
extern void Gt2_CloseAllConnections(int *p);
/* This caller passes a handle although the current callee C ignores it. */
extern void GsNat_CancelNegotiation(int handle);

#define B(off) (*(unsigned char *)((char *)DwcMatch_GetWork() + (off)))
#define I(off) (*(int *)((char *)DwcMatch_GetWork() + (off)))
int func_0204fcc0(int a, int b, int unused2) {
    if (func_020469b4() != 5) return 0;
    if (B(0x15) == 2) return 1;
    if (a != 0) {
        DwcMatch_Fail(a, (b + 0xfffec780));
        return 1;
    }
    B(0x2d0) = 0;
    if (B(0x1a9) == 1 || B(0x1a8) == 1 || B(0x1a8) == 2) return 1;
    if (I(0x19c) != 0) {
        GsNat_CancelNegotiation(I(0x19c));
        I(0x19c) = 0;
    }
    if (B(0xd) != 0) {
        if (B(0x1a8) == 0) {
            B(0x1a8) = 3;
            Gt2_CloseAllConnections(**(int ***)((char *)DwcMatch_GetWork() + 4));
        }
    } else if (B(0x15) == 3) {
        DwcMatch_Fail(6, 0xfffec5d2);
    } else if (I(0x208) != 0) {
        func_0204be40();
    } else if (I(0x1a0) == 1) {
        unsigned long long t;
        void *p;
        DwcMatch_SetState(0x12);
        p = DwcMatch_GetWork();
        t = OS_GetTick();
        *(int *)((char *)p + 0x1f0) = (int)t;
        *(int *)((char *)p + 0x1f4) = (int)(t >> 32);
    } else {
        func_0204bf44(1);
    }
    return 1;
}

