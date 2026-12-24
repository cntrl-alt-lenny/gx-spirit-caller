#include "ov004_wifi.h"

extern const u8 gOv004_KeyPalettes[];
extern const u8 gOv004_KeyboardButtonPalettes[];

static inline void setPalette(UiOam *sprite, int palette) {
    sprite->attr01 &= ~0xc00;
    sprite->attr2 = (sprite->attr2 & ~0xf000) | (palette << 12);
}

void Ov004_SetKeyLit(int index, int state) {
    if (index < 0) {
        return;
    }
    if (index < 47) {
        setPalette(gOv004_Keyboard->keys[index], gOv004_KeyPalettes[state]);
    } else if (index - 47 < 4) {
        setPalette(gOv004_Keyboard->functionKeys[index - 47], gOv004_KeyPalettes[state]);
    } else {
        Ov004_SetSpritePalette(gOv004_Keyboard->buttons[index - 51], UI_WHOLE_SPRITE, 0,
                               gOv004_KeyboardButtonPalettes[state]);
    }
}
