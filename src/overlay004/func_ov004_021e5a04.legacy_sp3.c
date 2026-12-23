/* func_ov004_021e5a04: slide the on-screen keyboard down until it reaches its
 * hidden position, then move on to the next task. */

#include "ov004_wifi.h"

static inline void GetSpritePosition(const UiOam *sprite, u32 *x, u32 *y) {
    *x = (sprite->attr01 & 0x01ff0000) >> 16;
    *y = sprite->attr01 & 0xff;
}

void func_ov004_021e5a04(UiTask *task, void *arg) {
    int x;
    int y;

    GetSpritePosition(data_ov004_02293b1c->keys[12], (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > data_ov004_0220906c[12].y) {
        func_ov004_021e4b78(data_ov004_02293b1c->layout, 1, y);
        return;
    }
    func_ov004_021e4b78(data_ov004_02293b1c->layout, 1, data_ov004_0220906c[12].y);
    func_ov004_021e4b78(data_ov004_02293b1c->layout, 2, 0xc0);
    func_ov004_02200acc(task, func_ov004_021e5954);
}
