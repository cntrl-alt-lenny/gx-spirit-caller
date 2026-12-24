#include "../game/ov019_core.h"

/* Adds the row of sprites that shows a text drawn by Ov019_DrawSpriteText. */
void Ov019_AddTextSprites(int x, int y, int tile, int palette, int width) {
    Sprite sprite;
    int count = width / 32;
    int i;

    for (i = 0; i < count; i++) {
        sprite.attr01 = ATTR01_Y(y) | ATTR01_32X16 | ATTR01_X(x);
        sprite.attr2 = tile | ATTR2_PRIORITY(2) | ATTR2_PALETTE(palette);
        MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
        x += 32;
        tile += 2;
    }
}
