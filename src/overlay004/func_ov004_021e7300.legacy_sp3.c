#include "ov004_wifi.h"

typedef struct {
    UiPoint position;
    UiPoint size;
} LabelRect;

extern const u8 data_ov004_022092d4[];
extern const u8 data_ov004_022092d8[];
extern const UiPoint data_ov004_022092e8;
extern const UiPoint data_ov004_022092ec;
extern const LabelRect data_ov004_02209310;
extern const u16 data_ov004_02209334[];

static inline void hideSprite(UiOam *sprite) {
    sprite->attr01 = (sprite->attr01 & 0xc1fffcff) | 0x200;
}

void func_ov004_021e7300(void) {
    int i;
    int index;
    int j;
    LabelRect rect = data_ov004_02209310;
    int tile;
    u16 text[2];

    rect.size = data_ov004_022092e8;
    data_ov004_02293b20 = func_ov004_021ff97c(sizeof(NumberPad), 4);
    data_ov004_02293b20->typed = 0x1f;
    data_ov004_02293b20->cursor = 0;
    data_ov004_02293b20->canDelete = 1;
    data_ov004_02293b20->canType = 1;
    data_ov004_02293b20->canConfirm = 1;

    for (i = 0; i < 10; i++) {
        data_ov004_02293b20->digits[i] = func_ov004_021fe7f0(0, 0x36);
        hideSprite(data_ov004_02293b20->digits[i]);
        data_ov004_02293b20->digits[i]->priority = 3;
    }
    for (i = 0; i < 2; i++) {
        data_ov004_02293b20->smallKeys[i] = func_ov004_021fe7f0(0, data_ov004_022092d4[i]);
        hideSprite(data_ov004_02293b20->smallKeys[i]);
        data_ov004_02293b20->smallKeys[i]->priority = 3;
    }
    for (i = 0; i < 2; i++) {
        data_ov004_02293b20->wideKeys[i] = func_ov004_021fe7a8(0, data_ov004_022092d8[i], 1);
        func_ov004_021fe3b8(data_ov004_02293b20->wideKeys[i], -1, 0x200, 0);
        func_ov004_021fe1b0(data_ov004_02293b20->wideKeys[i], -1, 3);
    }

    text[1] = 0;
    for (i = 0; i < 4; i++) {
        data_ov004_02293b20->canvases[i] = func_ov004_021ff340(
            0, data_ov004_022092ec.x, data_ov004_022092ec.y, 0, &tile, 0);
        index = i * 3;
        rect.position.x = 0;
        for (j = 0; j < 3; j++, index++, rect.position.x += 0x20) {
            text[0] = data_ov004_02209334[index];
            func_ov004_021fee8c(data_ov004_02293b20->canvases[i], rect.position.x, rect.position.y,
                                rect.size.x, rect.size.y, 2, 0x480, text);
        }
        data_ov004_02293b20->rows[i] = func_ov004_021fe510(0, tile, 0);
    }

    data_ov004_02293b20->cursorSprite = func_ov004_021fe7a8(0, 0x44, 1);
    func_ov004_021fe3b8(data_ov004_02293b20->cursorSprite, -1, 0x200, 0);
    func_ov004_021fe1b0(data_ov004_02293b20->cursorSprite, -1, 2);
    data_ov004_02293b20->task = func_ov004_02200b60(0, func_ov004_021e71bc, 0, 0x78);
    func_ov004_021e6508(0, 0xc0);
}
