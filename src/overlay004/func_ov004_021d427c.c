#include "ov004_core.h"

extern int  func_ov004_021c9d60(int a, int b);
extern void func_ov004_021d8798(void *tag, int v, int n);

int func_ov004_021d427c(void *arg0) {
    int flag;

    if (*(int *)((char *)arg0 + 0x38) != 0) {
        *(int *)((char *)arg0 + 0x38) = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d8798(data_ov004_022915e8, func_ov004_021c9d60(0, 0x11), 0x12);
    }

    if (*(int *)data_ov004_022915e8 != 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        return flag;
    }

    *(int *)((char *)arg0 + 0x30) = 0x5;
    *(int *)((char *)arg0 + 0x38) = 1;
    *(int *)((char *)arg0 + 0x3c) = 0;
    return 0;
}
