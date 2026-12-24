#include "../game/ov019_core.h"

/* Adds the sprite of a number to the left of an icon. */
void Ov019_AddNumberSprite(int x, int y, int priority, int number, int palette) {
    Sprite sprite;

    sprite.attr01 = ATTR01_X(x - 13) | (ATTR01_Y(y + 2) | ATTR01_16X16);
    sprite.attr2 = (number + NUMBERS_TILE) | ATTR2_PRIORITY(priority) | ATTR2_PALETTE(palette);
    MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
}
