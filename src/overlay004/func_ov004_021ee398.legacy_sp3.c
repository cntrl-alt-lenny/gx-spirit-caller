#include "ov004_wifi.h"

extern u8 data_ov004_0220955c[];
extern u8 data_ov004_02209544[];

static inline void SetPosition(UiOam *oam, int x, int y) {
    oam->attr01 = (oam->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021ee398(void) {
    int sel = data_ov004_02293bb8->length;
    int col = sel & 0xf;
    int row = sel >> 4;

    if ((u32)sel >= 0x20) {
        col = 0xf;
        row = 1;
    }
    SetPosition(data_ov004_02293bb8->cursor, data_ov004_0220955c[col], data_ov004_02209544[row]);
}
