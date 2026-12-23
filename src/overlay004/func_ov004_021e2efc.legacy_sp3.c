#include "ov004_wifi.h"

extern const u8 data_ov004_02208f60[];
extern const UiPoint data_ov004_02208f64;

static inline void setMode(UiOam *sprite, int mode, int palette) {
    sprite->attr01 = (sprite->attr01 & ~0xc00) | (mode << 10);
    sprite->attr2 = (sprite->attr2 & ~0xf000) | (palette << 12);
}

static inline void setPosition(UiOam *sprite, int x, int y) {
    sprite->attr01 = (sprite->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021e2efc(UiTask *task, void *arg) {
    int index;

    data_ov004_02293ac4->frame = func_0208bd88(data_ov004_02293ac4->frame + 1, 0x28);
    index = func_0208bde0(data_ov004_02293ac4->frame, 5) + 0x47;
    func_ov004_021fe828(0, index, data_ov004_02293ac4->oam);
    data_ov004_02293ac4->oam->attr2 = (data_ov004_02293ac4->oam->attr2 & ~0xc00) | 0x400;
    setMode(data_ov004_02293ac4->oam, 0, data_ov004_02208f60[data_ov004_02293ac4->type]);
    setPosition(data_ov004_02293ac4->oam, data_ov004_02208f64.x, data_ov004_02208f64.y);
}
