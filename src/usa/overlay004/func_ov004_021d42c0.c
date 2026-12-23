#include "../game/ov004_core.h"

extern char data_ov004_02291388[];
extern char *func_0202c06c(int id);
extern void func_ov004_021d86ac(void *tag, char *v, int n);

int func_ov004_021d42c0(Ov004State *arg0) {
    int flag;

    if (arg0->entered != 0) {
        arg0->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d86ac(data_ov004_02291388, func_0202c06c(0x669), 2);
    }

    if (*(int *)data_ov004_02291388 != 0) {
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
