#include "../game/ov017_core.h"

/* Adds the row of sprites that shows a text drawn by Ov017_DrawSpriteText. */
void Ov017_AddTextSprites(int x, int y, int tile, int palette, int width) {
    Sprite sprite;
    int i;
    u32 attr0;
    int count = width / 32;

    i = 0;
    if (count <= 0) {
        return;
    }
    attr0 = ATTR01_Y(y) | ATTR01_32X16;
    do {
        sprite.attr01 = attr0 | ATTR01_X(x);
        sprite.attr2 = tile | ATTR2_PALETTE(palette);
        MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
        x += 32;
        tile += 2;
    } while (++i < count);
}
