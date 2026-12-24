#include "../game/match_record.h"

extern void DwcMatch_Fail(int a, int b);

int func_0204989c(int a0) {
    MatchRecord *p;
    if (a0 != 0) {
        return 1;
    }
    p = DwcMatch_GetWork();
    if (p->mode != 3) {
        p = DwcMatch_GetWork();
        (p->unk175)++;
    }
    p = DwcMatch_GetWork();
    if (p->mode == 3) {
        goto tail;
    }
    p = DwcMatch_GetWork();
    if (p->unk175 < 5) {
        goto ret1;
    }
tail:
    DwcMatch_Fail(6, 0xfffeae6c);
    return 0;
ret1:
    return 1;
}
