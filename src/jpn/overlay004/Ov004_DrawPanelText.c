#include "../game/ov004_core.h"

#define PANEL_TEXT_PICTURES 0x400

void Ov004_DrawPanelText(int x, int y, int index) {
    int i;
    Sprite sprite;

    for (i = 0; i < 4; i++) {
        sprite.attr01 = ATTR01_Y(y) | ATTR01_32X16 | ATTR01_X(x);
        sprite.attr2 =
            (index * 2048 / 2 + PANEL_TEXT_PICTURES + i * 512 / 2) / 128 | ATTR2_PALETTE(8);
        *SpriteList_Add(ENGINE_MAIN, 0) = sprite;
        x += 32;
    }
}
