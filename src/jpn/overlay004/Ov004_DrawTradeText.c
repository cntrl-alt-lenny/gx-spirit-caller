#include "../game/ov004_core.h"

#define TRADE_TEXT_PICTURES 0x80

void Ov004_DrawTradeText(int x, int y, int index) {
    Sprite sprite;
    int i;

    for (i = 0; i < 6; i++) {
        sprite.attr01 = (ATTR01_Y(y) | ATTR01_32X16) | ATTR01_X(x);
        sprite.attr2 = ((index * 3 * 1024 / 2 + TRADE_TEXT_PICTURES + i * 512 / 2) / 128) |
                       ATTR2_PALETTE(2);
        *SpriteList_Add(ENGINE_SUB, 0) = sprite;
        x += 32;
    }
}
