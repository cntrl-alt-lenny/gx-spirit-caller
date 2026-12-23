#include "../game/match_record.h"

extern int func_02045230(void);
extern int func_02046948(void);

int func_02051dc4(void) {
    if (func_02045230() != 0) {
        return 0;
    }
    if (func_0204987c() == 0) {
        goto ret0;
    }
    if (func_02046948() != 5) {
        goto ret0;
    }
    if (func_0204987c()->unk1a1 == 0) {
        goto ret1;
    }
ret0:
    return 0;
ret1:
    return 1;
}
