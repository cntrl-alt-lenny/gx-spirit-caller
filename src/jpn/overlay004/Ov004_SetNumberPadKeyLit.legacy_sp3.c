#include "ov004_wifi.h"

extern const u8 gOv004_NumberPadButtonPalettes[];
extern const u8 gOv004_NumberPadKeyPalettes[];

static inline void setColor(UiOam *sprite, int state) {
    sprite->attr01 &= ~0xc00;
    sprite->attr2 = (sprite->attr2 & ~0xf000) | (gOv004_NumberPadKeyPalettes[state] << 12);
}

void Ov004_SetNumberPadKeyLit(int index, int state) {
    if (index < 0) {
        return;
    }
    if (index < 10) {
        setColor(gOv004_NumberPad->digits[index], state);
    } else if (index - 10 < 2) {
        setColor(gOv004_NumberPad->smallKeys[index - 10], state);
    } else {
        Ov004_SetSpritePalette(gOv004_NumberPad->wideKeys[index - 12], UI_WHOLE_SPRITE, 0,
                               gOv004_NumberPadButtonPalettes[state]);
    }
}
