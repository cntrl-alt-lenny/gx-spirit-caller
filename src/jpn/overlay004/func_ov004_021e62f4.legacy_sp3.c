/* func_ov004_021e62f4: move one row of the on-screen number pad to a new
 * height while the pad slides in or out. A row holds up to three digit keys,
 * their text sprites and, on the lower rows, the wide keys. */

#include "ov004_wifi.h"

typedef UiSprite UiSprite;
typedef UiCanvas UiCanvas;

typedef struct {
    u8 count[5];
} RowCounts;

extern const RowCounts data_ov004_02209098;
extern const RowCounts data_ov004_022090a0;
extern const RowCounts data_ov004_022090a8;
extern const UiPoint data_ov004_022090b8[];
extern const UiPoint data_ov004_022090c0[];
extern const UiPoint data_ov004_022090f0[];

static inline void ShowSprite(UiOam *sprite) {
    sprite->attr01 = sprite->attr01 & 0xc1fffcff;
}

static inline void SetSpritePosition(UiOam *sprite, int x, int y) {
    sprite->attr01 = (sprite->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021e62f4(int row, int y) {
    const RowCounts digits = data_ov004_022090a0;
    const RowCounts smallKeys = data_ov004_022090a8;
    const RowCounts wideKeys = data_ov004_02209098;
    int key;
    int i;

    for (i = 0, key = row * 3; i < digits.count[row]; i++, key++) {
        ShowSprite(data_ov004_022938c0->digits[key]);
        SetSpritePosition(data_ov004_022938c0->digits[key], data_ov004_022090f0[key].x, y);
    }

    if (row < 4) {
        func_ov004_021feb7c(data_ov004_022938c0->canvases[row], data_ov004_022090f0[row * 3].x, y,
                            data_ov004_022938c0->rows[row], 2);
    }

    for (i = 0; i < smallKeys.count[row]; i++) {
        ShowSprite(data_ov004_022938c0->smallKeys[i]);
        SetSpritePosition(data_ov004_022938c0->smallKeys[i], data_ov004_022090b8[i].x, y);
    }

    for (i = 0; i < wideKeys.count[row]; i++) {
        func_ov004_021fe158(data_ov004_022938c0->wideKeys[i], -1, 0, 0);
        func_ov004_021fdfc4(data_ov004_022938c0->wideKeys[i], -1, data_ov004_022090c0[i].x, y);
    }
}
