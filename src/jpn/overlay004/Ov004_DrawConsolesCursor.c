#include "../game/ov004_core.h"

extern const CursorFlips gOv004_ConsolesCursorFlips;

void Ov004_DrawConsolesCursor(int x, int y, int width, int height) {
    Sprite sprite;
    CursorFlips flips;
    int i;

    sprite.attr01 = ATTR01_16X16;
    sprite.attr2 = ATTR2_PALETTE(1) | ATTR2_PRIORITY(2) | CURSOR_TILE;
    flips = gOv004_ConsolesCursorFlips;
    width -= 10;
    y -= 3;
    height -= 10;
    x -= 3;
    for (i = 0; i < 4; i++) {
        int isBottom = i > 1 ? 1 : 0;
        int cornerX = x + width * (i & 1);
        int cornerY = y + height * isBottom;

        sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | (u8)cornerY | ((u32)(cornerX << 23) >> 7);
        sprite.attr01 = (sprite.attr01 & ~ATTR01_CORNER_MASK) | flips.attr01[i];
        MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
    }
}
