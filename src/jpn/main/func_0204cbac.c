#include "../game/match_record.h"

extern void DwcMatch_SetState(int x);
extern int func_0204b7dc(int a0, int a1);
extern int func_0204bd50(int a0);
extern void func_0204be8c(void);
extern void func_0204bed0(int a);
extern int func_0204cf08(int a, int b, int c);
extern void GsNat_CancelNegotiation(int unused0);
typedef struct Mgr Mgr;
extern void GsReport_ReportStateChange(Mgr *m);
extern long long OS_GetTick(void);
int func_0204cbac(int a0) {
    int flag;
    MatchRecord *p;
    int i;
    if (DwcMatch_GetWork()->unk17 != 0 && DwcMatch_GetWork()->unk20 == DwcMatch_GetWork()->unk1f8) {
        flag = 0;
    } else {
        flag = 1;
    }
    if (flag != 0) {
        DwcMatch_GetWork()->unk17 = 0;
        DwcMatch_GetWork()->unk20 = 0;
        GsReport_ReportStateChange(*(Mgr **)((char *)DwcMatch_GetWork() + 0x10));
    }
    if (DwcMatch_GetWork()->count < 31) {
        p = DwcMatch_GetWork();
        *(int *)((char *)p + (DwcMatch_GetWork()->count + 1) * 4 + 0xf4) = 0;
    }
    DwcMatch_GetWork()->unk3c4 = 0xff;
    if (DwcMatch_GetWork()->unk194 != 0) {
        GsNat_CancelNegotiation(DwcMatch_GetWork()->unk194);
        DwcMatch_GetWork()->unk194 = 0;
    }
    p = DwcMatch_GetWork();
    p->unk14 = DwcMatch_GetWork()->count;
    DwcMatch_GetWork()->unk1fc = 0;
    if (flag == 0) {
        if (DwcMatch_GetWork()->mode != 3) func_0204be8c();
    } else if (DwcMatch_GetWork()->mode == 0) {
        long long time;
        DwcMatch_SetState(3);
        DwcMatch_GetWork()->unke8 = 2;
        p = DwcMatch_GetWork();
        time = OS_GetTick();
        *(int *)((char *)p + 0xec) = (int)time;
        *(int *)((char *)p + 0xf0) = (int)(time >> 32);
    } else if (DwcMatch_GetWork()->mode == 1) {
        DwcMatch_SetState(4);
        func_0204cf08(1, 0, 0);
    } else if (DwcMatch_GetWork()->mode == 2) {
        DwcMatch_SetState(14);
        DwcMatch_GetWork()->unk1d0 = 0;
        DwcMatch_GetWork()->unk1aa = 0;
        func_0204bd50(a0);
        for (i = 1; i <= DwcMatch_GetWork()->count; i++) {
            if (func_0204b7dc(DwcMatch_GetWork()->unkf4[i], 13) == 0) return 0;
        }
        if (DwcMatch_GetWork()->count == 0) func_0204bed0(2);
    }
    return 1;
}
