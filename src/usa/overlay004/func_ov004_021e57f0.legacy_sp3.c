/* func_ov004_021e57f0: slide the on-screen keyboard down until it reaches its
 * hidden position, then move on to the next task. */

#include "ov004_wifi.h"

static inline void GetSpritePosition(const UiOam *sprite, u32 *x, u32 *y) {
    *x = (sprite->attr01 & 0x01ff0000) >> 16;
    *y = sprite->attr01 & 0xff;
}

void func_ov004_021e57f0(UiTask *task, void *arg) {
    int x;
    int y;

    GetSpritePosition(data_ov004_022938bc->keys[12], (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > data_ov004_02208e0c[12].y) {
        func_ov004_021e4964(data_ov004_022938bc->layout, 1, y);
        return;
    }
    func_ov004_021e4964(data_ov004_022938bc->layout, 1, data_ov004_02208e0c[12].y);
    func_ov004_021e4964(data_ov004_022938bc->layout, 2, 0xc0);
    func_ov004_0220086c(task, func_ov004_021e5740);
}
