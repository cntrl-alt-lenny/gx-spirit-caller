#include "ov004_wifi.h"

extern const UiPoint data_ov004_022090f0[];

static inline void GetSpritePosition(const UiOam *sprite, u32 *x, u32 *y) {
    *x = (sprite->attr01 & 0x01ff0000) >> 16;
    *y = sprite->attr01 & 0xff;
}

void func_ov004_021e6dd4(struct UiTask *task, void *arg) {
    int x;
    int y;

    GetSpritePosition(data_ov004_022938c0->digits[9], (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > data_ov004_022090f0[9].y) {
        func_ov004_021e62f4(3, y);
        return;
    }
    func_ov004_021e62f4(3, data_ov004_022090f0[9].y);
    func_ov004_021e62f4(4, 0xc0);
    func_ov004_0220086c(task, func_ov004_021e6d50);
}
