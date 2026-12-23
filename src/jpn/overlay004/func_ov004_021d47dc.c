#include "../game/ov004_core.h"

extern void func_ov004_021d3ba8(void);

static inline int take_flag(Ov004State *rec) {
    if (rec->entered != 0) {
        rec->entered = 0;
        return 1;
    }
    return 0;
}

void func_ov004_021d47dc(Ov004State *rec) {
    if (take_flag(rec)) {
        func_ov004_021d3ba8();
    }
    if (++rec->step < 8) return;
    rec->state = 0x29;
    rec->entered = 1;
    rec->step = 0;
}
