#include "game/ov004_core.h"

extern char data_ov004_022915e8[];
extern char *func_0202c0c0(int id);
extern void func_ov004_021d8798(void *tag, char *v, int n);

int func_ov004_021d43a0(Ov004State *arg0) {
    int flag;

    if (arg0->entered != 0) {
        arg0->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d8798(data_ov004_022915e8, func_0202c0c0(0x669), 2);
    }

    if (*(int *)data_ov004_022915e8 != 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        return flag;
    }

    arg0->state = 7;
    arg0->entered = 1;
    arg0->step = 0;
    return 0;
}
