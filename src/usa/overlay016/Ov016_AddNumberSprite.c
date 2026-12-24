#include "../game/ov016_core.h"

/* Adds the sprite of a number to the left of an icon. */
void Ov016_AddNumberSprite(int x, int y, int priority, int number) {
    Sprite sprite;

    sprite.attr01 = ATTR01_X(x - 13) | (ATTR01_Y(y + 2) | ATTR01_16X16);
    sprite.attr2 = (number + NUMBERS_TILE) | ATTR2_PRIORITY(priority) | ATTR2_PALETTE(5);
    MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
}
