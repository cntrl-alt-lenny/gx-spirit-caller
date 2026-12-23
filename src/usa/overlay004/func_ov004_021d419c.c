#include "../game/ov004_core.h"

extern char data_ov004_02291388[];
extern char *func_ov004_021c9c80(int a, int b);
extern void func_ov004_021d86ac(void *tag, char *v, int n);

int func_ov004_021d419c(Ov004State *arg0) {
    int flag;

    if (arg0->entered != 0) {
        arg0->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d86ac(data_ov004_02291388, func_ov004_021c9c80(0, 0x11), 0x12);
    }

    if (*(int *)data_ov004_02291388 != 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        return flag;
    }

    arg0->state = 0x5;
    arg0->entered = 1;
    arg0->step = 0;
    return 0;
}
