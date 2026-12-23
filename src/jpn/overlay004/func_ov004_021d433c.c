#include "../game/ov004_core.h"

extern char *func_ov004_021c9c80(int a, int b);
extern int func_ov004_021d86ac(void *ctx, char *value, int flags);
extern void *func_02032638(void);
extern void func_02033224(char *a0);
extern int data_ov004_02291388[];

int func_ov004_021d433c(Ov004State *p) {
    int flag;
    if (p->entered != 0) {
        p->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d86ac(data_ov004_02291388, func_ov004_021c9c80(0, 0x13), 4);
    }
    if (data_ov004_02291388[0] != 0) flag = 1;
    else flag = 0;
    if (flag) return flag;
    if (1 - data_ov004_02291388[2]) {
        func_02033224(func_02032638());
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
