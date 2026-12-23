#include "ov004_wifi.h"

static inline void GetObjPosition(const UiOam *task, u32 *x, u32 *y) {
    *x = (task->attr01 & 0x01ff0000) >> 16;
    *y = task->attr01 & 0xff;
}

void func_ov004_021e5fc0(UiTask *task, void *arg) {
    int x;
    int y;

    GetObjPosition(data_ov004_022938c0->digits[9], (u32 *)&x, (u32 *)&y);
    y += 0xc;
    func_ov004_021e62f4(3, y);
    if (y >= 0xc0) {
        func_ov004_0220086c(task, func_ov004_021e5f48);
    }
}
