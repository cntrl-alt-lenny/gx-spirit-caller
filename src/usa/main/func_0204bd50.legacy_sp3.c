#include "../game/match_record.h"

extern int *func_02046704(int a, int b);
extern void func_020624e8(int a);
extern void func_0204fbc4(int a, int b);

int func_0204bd50(int a0) {
    MatchRecord *h = DwcMatch_GetWork();
    h->unk204 = a0;
    h = DwcMatch_GetWork();
    int b = h->count + 1;
    int *p = func_02046704(a0, b);
    if (p != 0) {
        h = DwcMatch_GetWork();
        h->unk1a0 = 2;
        func_020624e8(*p);
        h = DwcMatch_GetWork();
        h->unk1a0 = 0;
        return 1;
    }
    h = DwcMatch_GetWork();
    b = h->count + 1;
    func_0204fbc4(a0, b);
    return 0;
}
