#include "ov004_wifi.h"

extern void *func_ov004_02200ad4(int list, TaskFunc func, void *arg, u8 priority, u8 unk);

void *func_ov004_02200b60(int list, TaskFunc func, void *arg, u8 priority) {
    return func_ov004_02200ad4(list, func, arg, priority, 0);
}
