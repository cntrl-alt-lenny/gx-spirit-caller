#include "ov004_wifi.h"

static inline void G2_GetOBJPosition(const UiOam *oam, unsigned long *px, unsigned long *py) {
    *px = (oam->attr01 & 0x01ff0000) >> 16;
    *py = oam->attr01 & 0xff;
}

void func_ov004_021e5ab4(UiTask *task, void *arg) {
    int x;
    int y;

    G2_GetOBJPosition(data_ov004_02293b1c->keys[0], (unsigned long *)&x, (unsigned long *)&y);
    y -= 0xc;
    if (y > data_ov004_0220906c[0].y) {
        func_ov004_021e4b78(data_ov004_02293b1c->layout, 0, y);
    } else {
        func_ov004_021e4b78(data_ov004_02293b1c->layout, 0, data_ov004_0220906c[0].y);
        func_ov004_021e4b78(data_ov004_02293b1c->layout, 1, 0xc0);
        func_ov004_02200acc(task, func_ov004_021e5a04);
    }
}
