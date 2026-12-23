#include "../game/match_record.h"

extern int func_02045230(void);
extern int func_020515a4(int a);

int func_02051e4c(void) {
    if (func_0204987c() == 0) {
        goto ret0;
    }
    if (func_0204987c()->unk1f8 == 0) {
        goto ret0;
    }
    if (func_02045230() == 0) {
        goto work;
    }
ret0:
    return 0;
work:
    {
        int r = func_020515a4(func_0204987c()->unk1f8);
        return r == 0;
    }
}
