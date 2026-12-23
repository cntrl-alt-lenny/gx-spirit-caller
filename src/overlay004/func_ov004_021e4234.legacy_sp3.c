#include "ov004_wifi.h"

static inline void GetObjPosition(const UiOam *oam, u32 *px, u32 *py) {
    *px = (oam->attr01 & 0x1ff0000) >> 16;
    *py = oam->attr01 & 0xff;
}

void func_ov004_021e4234(UiTask *task, void *arg) {
    int x;
    int y;

    GetObjPosition(data_ov004_02293b1c->keys[0], (u32 *)&x, (u32 *)&y);
    y += 0xc;
    func_ov004_021e4b78(data_ov004_02293b1c->layout, 0, y);
    if (y >= 0xc0) {
        func_ov004_02200acc(task, func_ov004_021e4154);
    }
}
