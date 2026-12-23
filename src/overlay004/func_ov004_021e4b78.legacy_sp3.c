#include "ov004_wifi.h"

typedef struct {
    u8 count[5];
} RowCounts;

extern const RowCounts data_ov004_0220902c;
extern const RowCounts data_ov004_02209034;
extern const RowCounts data_ov004_02209024;

static inline void showSprite(UiOam *sprite) {
    sprite->attr01 &= 0xc1fffcff;
}

static inline void setPosition(UiOam *sprite, int x, int y) {
    sprite->attr01 = (sprite->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021e4b78(int page, int row, int y) {
    const RowCounts keys = data_ov004_0220902c;
    const RowCounts markers = data_ov004_02209034;
    const RowCounts buttons = data_ov004_02209024;
    int index;
    int marker;
    int i;

    for (i = 0, index = row * 12; i < keys.count[row]; i++, index++) {
        showSprite(data_ov004_02293b1c->keys[index]);
        setPosition(data_ov004_02293b1c->keys[index], data_ov004_0220906c[index].x, y);
    }

    if (row < 4) {
        func_ov004_021feddc(data_ov004_02293b1c->canvases[page][row], data_ov004_0220906c[row * 12].x,
                            y, data_ov004_02293b1c->rows[row], 2);
    }

    marker = func_0208bd88(row + 3, 4);
    for (i = 0; i < markers.count[row]; i++) {
        showSprite(data_ov004_02293b1c->functionKeys[marker]);
        setPosition(data_ov004_02293b1c->functionKeys[marker], data_ov004_0220904c[marker].x, y);
    }

    for (i = 0; i < buttons.count[row]; i++) {
        func_ov004_021fe3b8(data_ov004_02293b1c->buttons[i], -1, 0, 0);
        func_ov004_021fe224(data_ov004_02293b1c->buttons[i], -1, data_ov004_02209044[i].x, y);
    }
}
