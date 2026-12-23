#include "../game/ov004_core.h"

extern char *func_ov004_021c9c80(int a, int b);
extern int func_ov004_021d86ac(void *ctx, char *value, int flags);
extern int data_ov004_02291388[];

int func_ov004_021d3f64(Ov004State *p) {
    int flag;
    if (p->entered != 0) {
        p->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d86ac(data_ov004_02291388, func_ov004_021c9c80(0, 13), 0x12);
    }
    if (data_ov004_02291388[0] != 0) flag = 1;
    else flag = 0;
    if (flag) return flag;
    p->state = 1;
    p->entered = 1;
    p->step = 0;
    return 0;
}
