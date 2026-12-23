#include "../game/match_record.h"

extern void *func_0204ea5c(int a, int b, int c, int d, int e, int f);

void *func_0204cdc8(int a0) {
    MatchRecord *ctx1 = func_0204987c();
    MatchRecord *ctx2 = func_0204987c();
    void *ret = func_0204ea5c(5, a0, ctx1->unk24[0],
                               ctx2->unka4[0], 0, 0);

    func_0204987c()->unk1fc = 0;

    return ret;
}
