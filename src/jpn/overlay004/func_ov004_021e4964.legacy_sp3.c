#include "ov004_wifi.h"

typedef struct {
    u8 count[5];
} RowCounts;

extern const RowCounts data_ov004_02208dcc;
extern const RowCounts data_ov004_02208dd4;
extern const RowCounts data_ov004_02208dc4;

static inline void showSprite(UiOam *sprite) {
    sprite->attr01 &= 0xc1fffcff;
}

static inline void setPosition(UiOam *sprite, int x, int y) {
    sprite->attr01 = (sprite->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021e4964(int page, int row, int y) {
    const RowCounts keys = data_ov004_02208dcc;
    const RowCounts markers = data_ov004_02208dd4;
    const RowCounts buttons = data_ov004_02208dc4;
    int index;
    int marker;
    int i;

    for (i = 0, index = row * 12; i < keys.count[row]; i++, index++) {
        showSprite(data_ov004_022938bc->keys[index]);
        setPosition(data_ov004_022938bc->keys[index], data_ov004_02208e0c[index].x, y);
    }

    if (row < 4) {
        func_ov004_021feb7c(data_ov004_022938bc->canvases[page][row], data_ov004_02208e0c[row * 12].x,
                            y, data_ov004_022938bc->rows[row], 2);
    }

    marker = func_0208bca0(row + 3, 4);
    for (i = 0; i < markers.count[row]; i++) {
        showSprite(data_ov004_022938bc->functionKeys[marker]);
        setPosition(data_ov004_022938bc->functionKeys[marker], data_ov004_02208dec[marker].x, y);
    }

    for (i = 0; i < buttons.count[row]; i++) {
        func_ov004_021fe158(data_ov004_022938bc->buttons[i], -1, 0, 0);
        func_ov004_021fdfc4(data_ov004_022938bc->buttons[i], -1, data_ov004_02208de4[i].x, y);
    }
}
