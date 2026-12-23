#include "game/ov004_core.h"

extern char *func_ov004_021c9d60(int a, int b);
extern int func_ov004_021d8798(void *ctx, char *value, int flags);
extern void *func_0203268c(void);
extern void func_02033278(char *a0);
extern int data_ov004_022915e8[];

int func_ov004_021d441c(Ov004State *p) {
    int flag;
    if (p->entered != 0) {
        p->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d8798(data_ov004_022915e8, func_ov004_021c9d60(0, 0x13), 4);
    }
    if (data_ov004_022915e8[0] != 0) flag = 1;
    else flag = 0;
    if (flag) return flag;
    if (1 - data_ov004_022915e8[2]) {
        func_02033278(func_0203268c());
        p->state = 10;
        p->entered = 1;
        p->step = 0;
        return 0;
    }
    p->state = 4;
    p->entered = 1;
    p->step = 0;
    return 0;
}
