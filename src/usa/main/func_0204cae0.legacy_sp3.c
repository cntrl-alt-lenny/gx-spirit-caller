#include "../game/match_record.h"

extern void func_0204bd18(void);
extern void DwcMatch_Fail(int a, int b);
extern void GsNat_CancelNegotiation(int a);
extern void func_0204be8c(void);
extern void DwcMatch_SetState(int a);
extern int func_0204ce1c(int a);

int func_0204cae0(int unused0) {
    int ret = 1;
    MatchRecord *p;

    if (DwcMatch_GetWork()->mode != 3) {
        goto mainwork;
    }

    if (DwcMatch_GetWork()->count != 0) {
        func_0204bd18();
    }
    DwcMatch_Fail(6, 0xfffec5d2);
    return 0;

mainwork:
    p = DwcMatch_GetWork();
    p->unk14 = DwcMatch_GetWork()->count;
    DwcMatch_GetWork()->unk200 = 0;
    if (DwcMatch_GetWork()->unk194 != 0) {
        GsNat_CancelNegotiation(DwcMatch_GetWork()->unk194);
        DwcMatch_GetWork()->unk194 = 0;
    }
    if (DwcMatch_GetWork()->count != 0) {
        func_0204be8c();
    } else {
        DwcMatch_SetState(4);
        ret = func_0204ce1c(0);
    }
    return ret;
}
