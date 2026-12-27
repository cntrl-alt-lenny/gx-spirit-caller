#include "../game/match_record.h"

extern int func_02046948(void);
extern void DwcMatch_SetState(int x);
extern int func_0204bdcc(void);
extern void func_0204bed0(int x);
extern void DwcMatch_Fail(void *a0, void *a1);
extern int Gt2_CloseAllConnections(int *p);
/* This caller passes a handle although the current callee C ignores it. */
extern void GsNat_CancelNegotiation(int handle);
extern unsigned long long OS_GetTick(void);

int func_0204fc4c(void *a, int b, int unused2) {
    if (func_02046948() != 5) return 0;
    if (DwcMatch_GetWork()->mode == 2) return 1;
    if (a != 0) {
        DwcMatch_Fail(a, (void *)(b + 0xfffec780));
        return 1;
    }
    DwcMatch_GetWork()->unk2c8[0] = 0;
    if (DwcMatch_GetWork()->unk1a1 == 1 || DwcMatch_GetWork()->unk1a0 == 1 || DwcMatch_GetWork()->unk1a0 == 2) return 1;
    if (DwcMatch_GetWork()->unk194 != 0) {
        GsNat_CancelNegotiation(DwcMatch_GetWork()->unk194);
        DwcMatch_GetWork()->unk194 = 0;
    }
    if (DwcMatch_GetWork()->count != 0) {
        if (DwcMatch_GetWork()->unk1a0 == 0) {
            DwcMatch_GetWork()->unk1a0 = 3;
            Gt2_CloseAllConnections(**(int ***)((char *)DwcMatch_GetWork() + 4));
        }
    } else if (DwcMatch_GetWork()->mode == 3) {
        DwcMatch_Fail((void *)6, (void *)0xfffec5d2);
    } else if (DwcMatch_GetWork()->unk200 != 0) {
        func_0204bdcc();
    } else if (DwcMatch_GetWork()->state == 1) {
        unsigned long long t;
        void *p;
        DwcMatch_SetState(0x12);
        p = DwcMatch_GetWork();
        t = OS_GetTick();
        *(int *)((char *)p + 0x1e8) = (int)t;
        *(int *)((char *)p + 0x1ec) = (int)(t >> 32);
    } else {
        func_0204bed0(1);
    }
    return 1;
}
