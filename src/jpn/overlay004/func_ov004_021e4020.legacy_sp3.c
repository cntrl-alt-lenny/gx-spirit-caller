#include "ov004_wifi.h"

static inline void GetObjPosition(const UiOam *oam, u32 *px, u32 *py) {
    *px = (oam->attr01 & 0x1ff0000) >> 16;
    *py = oam->attr01 & 0xff;
}

void func_ov004_021e4020(UiTask *task, void *arg) {
    int x;
    int y;

    GetObjPosition(data_ov004_022938bc->keys[0], (u32 *)&x, (u32 *)&y);
    y += 0xc;
    func_ov004_021e4964(data_ov004_022938bc->layout, 0, y);
    if (y >= 0xc0) {
        func_ov004_0220086c(task, func_ov004_021e3f40);
    }
}
