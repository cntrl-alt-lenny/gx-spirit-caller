#include "ov004_wifi.h"

typedef struct {
    UiPoint position;
    UiPoint size;
} LabelRect;

extern const u8 data_ov004_02209074[];
extern const u8 data_ov004_02209078[];
extern const UiPoint data_ov004_02209088;
extern const UiPoint data_ov004_0220908c;
extern const LabelRect data_ov004_022090b0;
extern const u16 data_ov004_022090d4[];

static inline void hideSprite(UiOam *sprite) {
    sprite->attr01 = (sprite->attr01 & 0xc1fffcff) | 0x200;
}

void func_ov004_021e70ec(void) {
    int i;
    int index;
    int j;
    LabelRect rect = data_ov004_022090b0;
    int tile;
    u16 text[2];

    rect.size = data_ov004_02209088;
    data_ov004_022938c0 = func_ov004_021ff71c(sizeof(NumberPad), 4);
    data_ov004_022938c0->typed = 0x1f;
    data_ov004_022938c0->cursor = 0;
    data_ov004_022938c0->canDelete = 1;
    data_ov004_022938c0->canType = 1;
    data_ov004_022938c0->canConfirm = 1;

    for (i = 0; i < 10; i++) {
        data_ov004_022938c0->digits[i] = func_ov004_021fe590(0, 0x36);
        hideSprite(data_ov004_022938c0->digits[i]);
        data_ov004_022938c0->digits[i]->priority = 3;
    }
    for (i = 0; i < 2; i++) {
        data_ov004_022938c0->smallKeys[i] = func_ov004_021fe590(0, data_ov004_02209074[i]);
        hideSprite(data_ov004_022938c0->smallKeys[i]);
        data_ov004_022938c0->smallKeys[i]->priority = 3;
    }
    for (i = 0; i < 2; i++) {
        data_ov004_022938c0->wideKeys[i] = func_ov004_021fe548(0, data_ov004_02209078[i], 1);
        func_ov004_021fe158(data_ov004_022938c0->wideKeys[i], -1, 0x200, 0);
        func_ov004_021fdf50(data_ov004_022938c0->wideKeys[i], -1, 3);
    }

    text[1] = 0;
    for (i = 0; i < 4; i++) {
        data_ov004_022938c0->canvases[i] = func_ov004_021ff0e0(
            0, data_ov004_0220908c.x, data_ov004_0220908c.y, 0, &tile, 0);
        index = i * 3;
        rect.position.x = 0;
        for (j = 0; j < 3; j++, index++, rect.position.x += 0x20) {
            text[0] = data_ov004_022090d4[index];
            func_ov004_021fec2c(data_ov004_022938c0->canvases[i], rect.position.x, rect.position.y,
                                rect.size.x, rect.size.y, 2, 0x480, text);
        }
        data_ov004_022938c0->rows[i] = func_ov004_021fe2b0(0, tile, 0);
    }

    data_ov004_022938c0->cursorSprite = func_ov004_021fe548(0, 0x44, 1);
    func_ov004_021fe158(data_ov004_022938c0->cursorSprite, -1, 0x200, 0);
    func_ov004_021fdf50(data_ov004_022938c0->cursorSprite, -1, 2);
    data_ov004_022938c0->task = func_ov004_02200900(0, func_ov004_021e6fa8, 0, 0x78);
    func_ov004_021e62f4(0, 0xc0);
}
