#include "../game/ov004_core.h"

#define TEXT_PICTURES 0xc80

void Ov004_DrawFriendsText(int x, int y, int index, int palette, int width) {
    int i;
    Sprite sprite;

    for (i = 0; i < width / 32; i++) {
        sprite.attr01 = ATTR01_Y(y) | ATTR01_32X16 | ATTR01_X(x);
        sprite.attr2 = (((index * width << 4) / 2 + TEXT_PICTURES + (i * 512) / 2) / 128) |
                       ATTR2_PRIORITY(2) | ATTR2_PALETTE(palette);
        *SpriteList_Add(ENGINE_SUB, 0) = sprite;
        x += 32;
    }
}
