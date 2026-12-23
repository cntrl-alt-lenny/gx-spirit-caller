#include "ov004_wifi.h"

static inline void GetObjPosition(const UiOam *obj, u32 *x, u32 *y) {
    *x = (obj->attr01 & 0x01ff0000) >> 16;
    *y = obj->attr01 & 0xff;
}

void func_ov004_021e61d4(void *obj) {
    int x;
    int y;

    GetObjPosition(data_ov004_02293b20->digits[9], (u32 *)&x, (u32 *)&y);
    y += 0xc;
    func_ov004_021e6508(3, y);
    if (y >= 0xc0) {
        func_ov004_02200acc(obj, func_ov004_021e615c);
    }
}
