#include "ov004_wifi.h"

extern const u8 data_ov004_022092d0[];
extern const u8 data_ov004_022092dc[];

static inline void setColor(UiOam *sprite, int state) {
    sprite->attr01 &= ~0xc00;
    sprite->attr2 = (sprite->attr2 & ~0xf000) | (data_ov004_022092dc[state] << 12);
}

void func_ov004_021e642c(int index, int state) {
    if (index < 0) {
        return;
    }
    if (index < 10) {
        setColor(data_ov004_02293b20->digits[index], state);
    } else if (index - 10 < 2) {
        setColor(data_ov004_02293b20->smallKeys[index - 10], state);
    } else {
        func_ov004_021fe330(data_ov004_02293b20->wideKeys[index - 12], -1, 0, data_ov004_022092d0[state]);
    }
}
