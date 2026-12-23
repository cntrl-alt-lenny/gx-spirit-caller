#include "ov004_wifi.h"

extern const u8 data_ov004_02208da4[];
extern const u8 data_ov004_02208da8[];

static inline void setPalette(UiOam *sprite, int palette) {
    sprite->attr01 &= ~0xc00;
    sprite->attr2 = (sprite->attr2 & ~0xf000) | (palette << 12);
}

void func_ov004_021e47fc(int index, int state) {
    if (index < 0) {
        return;
    }
    if (index < 47) {
        setPalette(data_ov004_022938bc->keys[index], data_ov004_02208da4[state]);
    } else if (index - 47 < 4) {
        setPalette(data_ov004_022938bc->functionKeys[index - 47], data_ov004_02208da4[state]);
    } else {
        func_ov004_021fe0d0(data_ov004_022938bc->buttons[index - 51], -1, 0, data_ov004_02208da8[state]);
    }
}
