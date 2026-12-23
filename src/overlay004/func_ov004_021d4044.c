#include "game/ov004_core.h"

extern char *func_ov004_021c9d60(int a, int b);
extern int func_ov004_021d8798(void *ctx, char *value, int flags);
extern int data_ov004_022915e8[];

int func_ov004_021d4044(Ov004State *p) {
    int flag;
    if (p->entered != 0) {
        p->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d8798(data_ov004_022915e8, func_ov004_021c9d60(0, 13), 0x12);
    }
    if (data_ov004_022915e8[0] != 0) flag = 1;
    else flag = 0;
    if (flag) return flag;
    p->state = 1;
    p->entered = 1;
    p->step = 0;
    return 0;
}
