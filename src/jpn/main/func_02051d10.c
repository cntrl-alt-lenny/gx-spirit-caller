#include "../game/match_record.h"

extern int Dwc_HasError(void);
extern int func_02046948(void);
extern void func_0204f7ac(void);

int func_02051d10(void (*fn)(int), int arg) {
    if (Dwc_HasError() != 0) goto fail;
    if (DwcMatch_GetWork() == 0) goto fail;
    if (DwcMatch_GetWork()->mode != 2) goto fail;

    if (func_02046948() == 5) goto ok;
    if (func_02046948() == 6) goto ok;

fail:
    return 0;

ok:
    if (DwcMatch_GetWork()->state == 0xa) {
        MatchRecord *p = DwcMatch_GetWork();
        p->unk16 = DwcMatch_GetWork()->count;
        func_0204f7ac();
        if (fn != 0) {
            fn(arg);
        }
    } else {
        DwcMatch_GetWork()->unk474 = (void *)fn;
        DwcMatch_GetWork()->unk478 = arg;
        DwcMatch_GetWork()->unk1a6 = 1;
    }
    return 1;
}
