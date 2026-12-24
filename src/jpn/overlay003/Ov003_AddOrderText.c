#include "../game/ov003_core.h"

void Ov003_AddOrderText(Janken *janken, int side, int order, int palette, int x) {
    Sprite sprite;
    int i;
    int left = x;
    int y = order * ORDER_ROW_HEIGHT + 148;
    int engine = SIDE_ENGINE(side);
    int tile = order ? ORDER_TEXT_TILE(1) / 4 : ORDER_TEXT_TILE(0) / 4;

    for (i = 0; i < ORDER_TEXT_SPRITES; i++) {
        sprite.attr01 = ATTR01_Y(y) | ATTR01_32X16 | ATTR01_X(left + 20);
        sprite.attr2 = tile | ATTR2_PRIORITY(1) | ATTR2_PALETTE(palette);
        MIi_CpuCopy16(&sprite, SpriteList_Add(engine, 0), SPRITE_SIZE);
        left += 32;
        tile += 2;
    }
}
