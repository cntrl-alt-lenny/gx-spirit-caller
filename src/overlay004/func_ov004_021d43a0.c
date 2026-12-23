#include "ov004_core.h"

extern int func_0202c0c0(int id);
extern void func_ov004_021d8798(void *tag, int v, int n);

int func_ov004_021d43a0(void *arg0) {
    int flag;

    if (*(int *)((char *)arg0 + 0x38) != 0) {
        *(int *)((char *)arg0 + 0x38) = 0;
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

    *(int *)((char *)arg0 + 0x30) = 7;
    *(int *)((char *)arg0 + 0x38) = 1;
    *(int *)((char *)arg0 + 0x3c) = 0;
    return 0;
}
