#include "../game/match_record.h"

extern void func_0204ffe0(int a, int b);

int func_0204989c(int a0) {
    MatchRecord *p;
    if (a0 != 0) {
        return 1;
    }
    p = func_0204987c();
    if (p->mode != 3) {
        p = func_0204987c();
        (p->unk175)++;
    }
    p = func_0204987c();
    if (p->mode == 3) {
        goto tail;
    }
    p = func_0204987c();
    if (p->unk175 < 5) {
        goto ret1;
    }
tail:
    func_0204ffe0(6, 0xfffeae6c);
    return 0;
ret1:
    return 1;
}
