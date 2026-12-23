#include "ov004_wifi.h"

extern const u8 data_ov004_02209070[];
extern const u8 data_ov004_0220907c[];

static inline void setColor(UiOam *sprite, int state) {
    sprite->attr01 &= ~0xc00;
    sprite->attr2 = (sprite->attr2 & ~0xf000) | (data_ov004_0220907c[state] << 12);
}

void func_ov004_021e6218(int index, int state) {
    if (index < 0) {
        return;
    }
    if (index < 10) {
        setColor(data_ov004_022938c0->digits[index], state);
    } else if (index - 10 < 2) {
        setColor(data_ov004_022938c0->smallKeys[index - 10], state);
    } else {
        func_ov004_021fe0d0(data_ov004_022938c0->wideKeys[index - 12], -1, 0, data_ov004_02209070[state]);
    }
}
