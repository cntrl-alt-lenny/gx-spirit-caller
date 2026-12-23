#include "../game/match_record.h"

extern int func_02045230(void);
extern int func_02046948(void);
extern void func_0204f7ac(void);

int func_02051d10(void (*fn)(int), int arg) {
    if (func_02045230() != 0) goto fail;
    if (func_0204987c() == 0) goto fail;
    if (func_0204987c()->mode != 2) goto fail;

    if (func_02046948() == 5) goto ok;
    if (func_02046948() == 6) goto ok;

fail:
    return 0;

ok:
    if (func_0204987c()->state == 0xa) {
        MatchRecord *p = func_0204987c();
        p->unk16 = func_0204987c()->count;
        func_0204f7ac();
        if (fn != 0) {
            fn(arg);
        }
    } else {
        func_0204987c()->unk474 = (void *)fn;
        func_0204987c()->unk478 = arg;
        func_0204987c()->unk1a6 = 1;
    }
    return 1;
}
