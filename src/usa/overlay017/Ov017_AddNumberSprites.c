#include "../game/ov017_core.h"

/* Adds a sprite for each digit, from the right; `digits` of them, or as many as needed for 0.
 * Returns the left edge. */
int Ov017_AddNumberSprites(ClosetMenu *menu, int number, int x, int y, int digits) {
    Sprite sprite;
    u32 attr0;

    if (digits == 0) {
        attr0 = ATTR01_Y(y) | ATTR01_16X16;
        do {
            int digit = number % 10;
            u16 attr2 = (u16)((digit + TIME_TILE) | ATTR2_PRIORITY(1) | ATTR2_PALETTE(1));

            x -= 8;
            sprite.attr2 = attr2;
            sprite.attr01 = attr0 | ATTR01_X(x);
            number = number / 10;
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
        } while (number > 0);
    } else {
        attr0 = ATTR01_Y(y) | ATTR01_16X16;
        do {
            int digit = number % 10;

            sprite.attr2 = (u16)((digit + TIME_TILE) | ATTR2_PRIORITY(1) | ATTR2_PALETTE(1));
            number = number / 10;
            x -= 8;
            sprite.attr01 = attr0 | ATTR01_X(x);
            MIi_CpuCopy16(&sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
        } while (--digits > 0);
    }
    return x;
}
