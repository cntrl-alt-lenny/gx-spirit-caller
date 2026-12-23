#include "ov004_wifi.h"

static inline void G2_GetOBJPosition(const UiOam *oam, unsigned long *px, unsigned long *py) {
    *px = (oam->attr01 & 0x01ff0000) >> 16;
    *py = oam->attr01 & 0xff;
}

void func_ov004_021e58a0(UiTask *task, void *arg) {
    int x;
    int y;

    G2_GetOBJPosition(data_ov004_022938bc->keys[0], (unsigned long *)&x, (unsigned long *)&y);
    y -= 0xc;
    if (y > data_ov004_02208e0c[0].y) {
        func_ov004_021e4964(data_ov004_022938bc->layout, 0, y);
    } else {
        func_ov004_021e4964(data_ov004_022938bc->layout, 0, data_ov004_02208e0c[0].y);
        func_ov004_021e4964(data_ov004_022938bc->layout, 1, 0xc0);
        func_ov004_0220086c(task, func_ov004_021e57f0);
    }
}
