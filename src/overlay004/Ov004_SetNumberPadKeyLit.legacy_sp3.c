#include "ov004_wifi.h"


static inline void setColor(UiOam *sprite, int state) {
    sprite->attr01 &= ~0xc00;
    sprite->attr2 = (sprite->attr2 & ~0xf000) | (gOv004_NumberPadKeyPalettes.values[state] << 12);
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
                               gOv004_NumberPadButtonPalettes.values[state]);
    }
}
