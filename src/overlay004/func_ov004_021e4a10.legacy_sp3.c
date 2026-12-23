#include "ov004_wifi.h"

extern const u8 data_ov004_02209004[];
extern const u8 data_ov004_02209008[];

static inline void setPalette(UiOam *sprite, int palette) {
    sprite->attr01 &= ~0xc00;
    sprite->attr2 = (sprite->attr2 & ~0xf000) | (palette << 12);
}

void func_ov004_021e4a10(int index, int state) {
    if (index < 0) {
        return;
    }
    if (index < 47) {
        setPalette(data_ov004_02293b1c->keys[index], data_ov004_02209004[state]);
    } else if (index - 47 < 4) {
        setPalette(data_ov004_02293b1c->functionKeys[index - 47], data_ov004_02209004[state]);
    } else {
        func_ov004_021fe330(data_ov004_02293b1c->buttons[index - 51], -1, 0, data_ov004_02209008[state]);
    }
}
