#include "../game/match_record.h"

extern void func_0204ea5c(int a, int b, int c, int d, int *e, int f);
extern int DwcMatch_CheckCommandResult(void);
extern long long OS_GetTick(void);

int func_0204b7dc(int a0, int a1) {
    int extra;
    int flag;
    if (a1 == 13) {
        extra = DwcMatch_GetWork()->unk204;
        flag = 1;
    } else {
        flag = 0;
    }
    func_0204ea5c(a1, a0, 0, 0, &extra, flag);
    if (DwcMatch_CheckCommandResult() != 0) {
        return 0;
    }
    {
        MatchRecord *h = DwcMatch_GetWork();
        long long v = OS_GetTick();
        h->unk1e0 = (int)v;
        h->unk1e4 = (int)(v >> 32);
    }
    return 1;
}
